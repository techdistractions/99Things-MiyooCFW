#!/usr/bin/env python3
"""Build a MiyooCFW IPK from the standalone ARM executable."""
import io, tarfile, subprocess, tempfile, sys
from pathlib import Path
root=Path(__file__).resolve().parent
binary=Path(sys.argv[1]).resolve()
out=Path(sys.argv[2]).resolve()
base='mnt/games/99things/'
control=b'Package: 99things\nVersion: 1.0-35\nArchitecture: all\nMaintainer: 4am.org\nSection: games\nPriority: optional\nDescription: 99Things! puzzle game for MiyooCFW ARM handhelds\n'
link=b'title=99Things!\ndescription=Find the matching things\nexec=/mnt/games/99things/99things.gpe\nicon=/mnt/games/99things/99things.png\n'
def archive(path,entries):
    with tarfile.open(path,'w:gz',format=tarfile.USTAR_FORMAT) as t:
        for name,data,mode in entries:
            i=tarfile.TarInfo('./'+name); i.size=len(data); i.mode=mode; t.addfile(i,io.BytesIO(data))
with tempfile.TemporaryDirectory() as tmp:
    d=Path(tmp); (d/'debian-binary').write_bytes(b'2.0\n')
    archive(d/'control.tar.gz',[('control',control,0o644)])
    archive(d/'data.tar.gz',[(base+'99things.gpe',binary.read_bytes(),0o755),(base+'99things.png',(root/'99things.png').read_bytes(),0o644),(base+'README.txt',(root/'README.md').read_bytes(),0o644),('mnt/gmenu2x/sections/games/99things',link,0o644)])
    if out.exists(): out.unlink()
    subprocess.run(['ar','rc',str(out),'debian-binary','control.tar.gz','data.tar.gz'],cwd=d,check=True)
