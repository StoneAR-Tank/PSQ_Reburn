"""Apply the roster change to the working copy of the native page source."""
from pathlib import Path
import sys


def apply(source):
    changes = [
        ('            for(size_t n=0;n<pools.size();++n)',
         '            const auto* actorValues=target->AsActorValueOwner();\n'
         '            for(size_t n=0;n<pools.size();++n)'),
        ('target->GetActorValue(pools[n])', 'actorValues->GetActorValue(pools[n])'),
        ('    for(size_t i=0;i<skills.size();++i){',
         '    const auto* actorValues=target->AsActorValueOwner();\n'
         '    for(size_t i=0;i<skills.size();++i){'),
        ('target->GetBaseActorValue(av)', 'actorValues->GetBaseActorValue(av)'),
    ]
    for before, after in changes:
        if source.count(before) != 1:
            raise ValueError('Unexpected native page source for ' + before)
        source = source.replace(before, after)
    return source


if __name__ == '__main__':
    src, dst = map(Path, sys.argv[1:])
    dst.write_text(apply(src.read_text('utf8')), 'utf8')
