"""Check distribution files, local documentation links and key coverage."""
from pathlib import Path
import configparser, re, subprocess
paths = subprocess.check_output(['git','ls-files','-z']).decode().split('\0')
for name in filter(None,paths):
    f=Path(name)
    if f.is_symlink() or f.suffix.lower() not in {'','.md','.cpp','.hpp','.py','.sh','.ini','.ld','.yml','.txt','.png'}:
        raise SystemExit('Review unexpected file '+name)
    if f.suffix=='.png':
        assert f.read_bytes().startswith(b'\x89PNG\r\n\x1a\n')
        continue
    text=f.read_text()
    assert not text.startswith('MZ') and '\0' not in text, name
    if f.suffix=='.md':
        for dest in re.findall(r'\]\(([^ )]+)\)',text):
            if not dest.startswith(('https://','#','mailto:')):
                assert (f.parent/dest.split('#')[0]).exists(), (name,dest)
cfg=configparser.ConfigParser()
cfg.optionxform=str
cfg.read('build/default.ini')
for section in cfg.sections():
    for key in cfg[section]:
        assert key in Path('docs/CONFIGURATION.md').read_text(), key
        assert '"'+key+'"' in Path('source/adapter.cpp').read_text(), key
print('Tracked file types, local links and configuration references passed')
