"""Canonicalize float32 STL export: weld micrometre noise and split collinear T edges.

No missing surface is inferred or filled. Fail if the original surfaces cannot form
a closed mesh after removing collapsed zero-area facets and matching their edges.
"""
from collections import Counter
import math
from pathlib import Path
import struct


def normal(t):
    a,b,c=t;u=[b[k]-a[k] for k in range(3)];v=[c[k]-a[k] for k in range(3)]
    return (u[1]*v[2]-u[2]*v[1],u[2]*v[0]-u[0]*v[2],u[0]*v[1]-u[1]*v[0])


def clean(path):
    raw=path.read_bytes();count=struct.unpack_from('<I',raw,80)[0];faces=[];removed=0;max_shift=0
    for i in range(count):
        row=struct.unpack_from('<12fH',raw,84+50*i);original=[tuple(row[k:k+3]) for k in (3,6,9)]
        t=[tuple(round(x,5) for x in p) for p in original]
        max_shift=max(max_shift,*(math.dist(a,b) for a,b in zip(original,t)))
        if len(set(t))<3 or sum(v*v for v in normal(t))<1e-16:removed+=1
        else:faces.append(t)
    split=0
    for iteration in range(12):
        edges=Counter(tuple(sorted([a,b])) for t in faces for a,b in zip(t,t[1:]+t[:1]))
        bad={e for e,n in edges.items() if n!=2}
        if not bad:break
        assert all(edges[e]==1 for e in bad),'Nonmanifold overlap cannot be repaired by collinear splitting'
        candidates={p for e in bad for p in e};new=[];changed=False
        for tri in faces:
            replacement=None
            for i in range(3):
                a,b,c=tri[i],tri[(i+1)%3],tri[(i+2)%3]
                if tuple(sorted([a,b])) not in bad:continue
                direction=[b[k]-a[k] for k in range(3)];length2=sum(v*v for v in direction);inside=[]
                for p in candidates:
                    t=sum((p[k]-a[k])*direction[k] for k in range(3))/length2
                    if not 1e-8<t<1-1e-8:continue
                    q=[a[k]+t*direction[k] for k in range(3)]
                    if math.dist(p,q)<1e-7:inside.append((t,p))
                if inside:
                    line=[a]+[p for _,p in sorted(inside)]+[b]
                    replacement=[[u,v,c] for u,v in zip(line,line[1:])];split+=len(inside);changed=True;break
            new+=replacement if replacement else [tri]
        assert changed,'Open STL edges cannot be matched without inventing geometry'
        faces=new
    else:raise AssertionError('Collinear edge normalization did not converge')
    assert max_shift<0.00001
    result=bytearray(b'CASE-2 canonical float32 STL; no inferred surfaces'.ljust(80,b' '))+struct.pack('<I',len(faces))
    for tri in faces:
        n=normal(tri);length=math.sqrt(sum(v*v for v in n));assert length>1e-8
        result+=struct.pack('<12fH',*[v/length for v in n],*[v for p in tri for v in p],0)
    path.write_bytes(result)
    return {'input_triangles':count,'output_triangles':len(faces),'collapsed_facets_removed':removed,
            'collinear_edge_splits':split,'max_vertex_rounding_mm':max_shift,'grid_mm':0.00001,
            'surface_inference_or_hole_filling':False}
