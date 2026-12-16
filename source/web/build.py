"""Assemble the release HTML without touching the published files."""
from pathlib import Path
import json
from hashlib import sha256

src=Path(__file__).resolve().parent
repo=src.parent.parent
out=src.parent/'build/site'
out.mkdir(parents=True,exist_ok=True)
read=lambda name:(src/name).read_text(encoding='utf-8')
release=json.loads(read('release.json'))
meta,files=release['meta'],release['files']
for name,path in files.items():
    assert (repo/path).is_file(),name
assert sha256((repo/files['worlds.sfc']).read_bytes()).hexdigest()==meta['sha']
cover=read('cover.html').replace('@@VERSION@@',meta['sha'][:12])
player=(read('player.html')
        .replace('@@PAD_CSS@@',read('joypad.css'))
        .replace('@@PAD_JS@@',read('joypad.js'))
        .replace('@@DATA@@',json.dumps(meta))
        .replace('@@ASSETS@@',json.dumps(files))
        .replace('href="data:,"','href="data/sprite2.png"')
        .replace('href="?play" id="brand"','href="./" id="brand"'))
(out/'index.html').write_text(cover,encoding='utf-8')
(out/'player.html').write_text(player,encoding='utf-8')
