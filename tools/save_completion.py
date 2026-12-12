"""One-off, pinned transition from the prior whole receipt to the complete game bank."""
import os
from pathlib import Path

import compiler_profiles as profiles
import publication
import whole_build as whole
from common import ROOT, identity, read_json, recipes, relative, write_json
from whole_link import require


PREVIOUS = '96682dd9309966215dd83a37c017d8cc542a976be0ab306d010739ca2638b9fc'
SOURCE = 'ef278c58a0f3d814159356f803387704b9bbd1f6e04a9f6580fc312f91eff345'
OBJECT = '0f1556b954b600d2f812893c731e560f77492fd31eaa9672db35f91d7dfc7fea'
DONOR = 'data_30_version_directory-77a30717f8'
FILES = [relative(whole.ADMISSION), 'build/whole/admission.json', 'build/whole/residuals.json',
         'build/whole/SIMANTW.EXE']


def inputs():
    return dict(receipt=identity(whole.ADMISSION), dependencies=whole.dependencies())


def check_request(args):
    require((args.component, args.through, args.profile, args.nt, args.supersede) ==
            ('antedit:8E56', 'antedit:9248', 'unit-zi', 'FILES', DONOR)
            and not (args.extra or args.migrate or args.also or args.with_data), 'wrong save/load request')
    row = read_json(whole.SPEC)['M87.OBJ']
    path = (ROOT / args.source).resolve(strict=True)
    require(path == ROOT / row['source'] == ROOT / 'src/whole/M87.c'
            and identity(path)['sha256'] == SOURCE and row['sha256'] == OBJECT
            and len(row['steering']) == 1 and row['steering'][0].strip(), 'wrong M87 input')
    require(args.steered in (None, row['steering'][0]), 'use the recorded disclosure')
    args.steered = row['steering'][0]
    state = inputs()
    require(state['receipt']['sha256'] == PREVIOUS, 'unexpected predecessor')
    previous = read_json(whole.ADMISSION)['dependencies']
    for name in (relative(whole.SPEC), relative(whole.link.SPEC), row['source']):
        previous['pins'][name] = state['dependencies']['pins'][name]
    require(previous == state['dependencies'], 'unexpected predecessor input drift')
    return state


def complete(result):
    """Build the successor in the isolated transaction only. Never accept the predecessor as exact."""
    import promote
    require(os.environ.get('TMP') and Path(os.environ['TMP']).resolve() == ROOT
            and (ROOT / 'build/request.json').is_file(), 'private integration stage required')
    request, = read_json(ROOT / 'build/request.json')
    member, = result['deliveries']
    require(request['finish_save'] and member['publics'] == 12 and member['component'] == 'antedit:8E56-9248'
            and result['after']['functions'] == 1137 and identity(whole.ADMISSION)['sha256'] == PREVIOUS,
            'unexpected completion scope')
    record, = result['audit']['transfers']
    require(record['source'] == DONOR and record['receiver'] == member['object_sha256']
            and record['initialized'] == [[8, 0x9390, 0x9f20]] and not record['retained_prefix'],
            'version directory transfer drift')
    cat = profiles.catalog()
    names = cat['contexts'][member['component']]['publics']
    historical = cat['active_zi']
    retired = {n: historical.pop(n) for n in names if n in historical}
    require(len(retired) == 5 and len(set(retired.values())) == 2, 'changed fragment scope')
    for path in set(retired.values()):
        require({n for n, v in retired.items() if v == path} == set(read_json(ROOT / path)['previous_targets']),
                'partial fragment retirement')
    write_json(profiles.CATALOG, cat)
    profiles.validate()
    current = recipes()
    require(all(current[n]['unit'] == member['unit'] and current[n]['comparison'] == 'member'
                and current[n]['profile'] == 'unit-zi' and not current[n].get('scaffold')
                and identity(ROOT / current[n]['source'])['sha256'] == SOURCE for n in names),
            'incomplete save/load member')
    if not request['publish']:
        promote.record_provenance(names, member['id'], request['steered'])
    # The old proof remains intact in the live checkout until install().
    whole.ADMISSION.unlink()
    proof = whole.execute(propose=True)
    publication.atomic_json(whole.ADMISSION, proof)
    require(whole.installed() == proof, 'whole replay input drift')
    result['independent_bank'] = dict(before=result['before'], after=result['after'])
    result['after'] = dict(result['after'], debt=0)
    result['natural'] = proof['natural']
