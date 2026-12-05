import math
from pathlib import Path

OUT = Path("build/liberty-models")
OUT.mkdir(parents=True, exist_ok=True)

CHARACTERS = {
    "elias_venn": {"skin": (0.72, 0.48, 0.32), "shirt": (0.12, 0.15, 0.19), "pants": (0.12, 0.18, 0.25), "shoes": (0.025, 0.025, 0.03), "accent": (0.55, 0.20, 0.07), "detail": "courier shoulder strap"},
    "mara_velez": {"skin": (0.65, 0.40, 0.27), "shirt": (0.06, 0.12, 0.22), "pants": (0.16, 0.18, 0.20), "shoes": (0.04, 0.04, 0.04), "accent": (0.85, 0.28, 0.05), "detail": "mechanic apron"},
    "jonah_pike": {"skin": (0.58, 0.36, 0.25), "shirt": (0.20, 0.24, 0.14), "pants": (0.12, 0.13, 0.13), "shoes": (0.035, 0.035, 0.035), "accent": (0.78, 0.70, 0.48), "detail": "union jacket band"},
    "silas_rook": {"skin": (0.74, 0.53, 0.39), "shirt": (0.12, 0.13, 0.17), "pants": (0.10, 0.10, 0.12), "shoes": (0.04, 0.04, 0.05), "accent": (0.58, 0.43, 0.16), "detail": "tailored coat"}
}

def build(name, palette, variant):
    vertices, faces = [], []
    def box(x, y, z, sx, sy, sz, material):
        start = len(vertices) + 1
        vertices.extend([(x-sx/2,y-sy/2,z-sz/2),(x+sx/2,y-sy/2,z-sz/2),(x+sx/2,y+sy/2,z-sz/2),(x-sx/2,y+sy/2,z-sz/2),(x-sx/2,y-sy/2,z+sz/2),(x+sx/2,y-sy/2,z+sz/2),(x+sx/2,y+sy/2,z+sz/2),(x-sx/2,y+sy/2,z+sz/2)])
        for face in [(0,3,2,1),(4,5,6,7),(0,1,5,4),(1,2,6,5),(2,3,7,6),(3,0,4,7)]:
            faces.append((material, tuple(start+i for i in face)))
    def ellipsoid(x,y,z,rx,ry,rz,material):
        start = len(vertices) + 1
        rings, segments = 6, 8
        for r in range(rings+1):
            phi = math.pi*r/rings
            for s in range(segments):
                theta = 2*math.pi*s/segments
                vertices.append((x+rx*math.sin(phi)*math.cos(theta),y+ry*math.sin(phi)*math.sin(theta),z+rz*math.cos(phi)))
        for r in range(rings):
            for s in range(segments):
                a=start+r*segments+s
                b=start+r*segments+(s+1)%segments
                c=start+(r+1)*segments+(s+1)%segments
                d=start+(r+1)*segments+s
                faces.append((material,(a,b,c,d)))
    def limb(a,b,r,material):
        direction=[b[i]-a[i] for i in range(3)]
        length=math.sqrt(sum(v*v for v in direction))
        u=[v/length for v in direction]
        ref=[0,0,1] if abs(u[2])<0.9 else [0,1,0]
        v=[u[1]*ref[2]-u[2]*ref[1],u[2]*ref[0]-u[0]*ref[2],u[0]*ref[1]-u[1]*ref[0]]
        norm=math.sqrt(sum(q*q for q in v)); v=[q/norm for q in v]
        w=[u[1]*v[2]-u[2]*v[1],u[2]*v[0]-u[0]*v[2],u[0]*v[1]-u[1]*v[0]]
        start=len(vertices)+1; segments=7
        for point in (a,b):
            for k in range(segments):
                t=2*math.pi*k/segments
                vertices.append(tuple(point[i]+r*(v[i]*math.cos(t)+w[i]*math.sin(t)) for i in range(3)))
        for k in range(segments):
            n=(k+1)%segments
            faces.append((material,(start+k,start+n,start+segments+n,start+segments+k)))
        faces.append((material,tuple(start+k for k in reversed(range(segments)))))
        faces.append((material,tuple(start+segments+k for k in range(segments))))
    box(0,0,.93,.46,.27,.62,"shirt")
    box(0,0,.47,.34,.25,.48,"pants")
    ellipsoid(0,0,1.53,.19,.18,.23,"skin")
    limb((-.15,0,1.18),(-.28,0,.75),.075,"shirt")
    limb((.15,0,1.18),(.28,0,.75),.075,"shirt")
    limb((-.11,0,.29),(-.13,0,.08),.09,"pants")
    limb((.11,0,.29),(.13,0,.08),.09,"pants")
    box(-.13,.035,.04,.23,.34,.09,"shoes")
    box(.13,.035,.04,.23,.34,.09,"shoes")
    box(0,-.139,.99,.07,.018,.37,"accent")
    if variant == 0:
        box(.18,-.15,.94,.07,.035,.54,"accent")
    elif variant == 1:
        box(0,-.15,.72,.34,.035,.38,"accent")
    elif variant == 2:
        box(0,-.15,.87,.43,.03,.09,"accent")
    else:
        box(0,-.15,.73,.08,.03,.42,"accent")
    ellipsoid(0,.005,1.69,.195,.185,.085,"accent",) if False else None
    ellipsoid(0,.005,1.69,.195,.185,.085,"accent")
    obj=[f"mtllib {name}.mtl",f"o {name}"]
    obj.extend("v %.5f %.5f %.5f"%v for v in vertices)
    current=None
    for material,face in faces:
        if material != current:
            obj.append("usemtl "+material); current=material
        obj.append("f "+" ".join(map(str,face)))
    (OUT/(name+".obj")).write_text("\n".join(obj)+"\n",encoding="utf-8")
    mtl=[]
    for material,rgb in palette.items():
        mtl.extend([f"newmtl {material}","Ka %.3f %.3f %.3f"%rgb,"Kd %.3f %.3f %.3f"%rgb,"Ks 0.05 0.05 0.05","Ns 8",""])
    (OUT/(name+".mtl")).write_text("\n".join(mtl),encoding="utf-8")

for index,(name,data) in enumerate(CHARACTERS.items()):
    build(name,{k:data[k] for k in ("skin","shirt","pants","shoes","accent")},index)

print("Generated 4 original low-poly character meshes.")
