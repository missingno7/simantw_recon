"""Lossless on-disk sharing for a derived report. No cached input to proof."""
from common import FormatError


def pack_report(value):
    """Deduplicate complete comparisons only in the derived verification report."""
    if isinstance(value, dict) and 'game' in value and 'shared_comparisons' not in value:
        rows, first = [], {}
        for row in value['game']:
            index = first.setdefault(id(row['comparison']), len(rows))
            if index != len(rows):
                row = dict(row, comparison={'same_as_game_row': index})
            rows.append(row)
        if len(first) != len(rows):
            return dict(value, game=rows, shared_comparisons=1)
    return value


def expand_report(value):
    if not isinstance(value, dict) or 'shared_comparisons' not in value:
        return value
    if value.pop('shared_comparisons') != 1:
        raise FormatError('unsupported comparison table')
    rows = value['game']
    for i, row in enumerate(rows):
        comparison = row['comparison']
        if 'same_as_game_row' in comparison:
            j = comparison['same_as_game_row']
            if (len(comparison) != 1 or type(j) is not int or not 0 <= j < i
                    or rows[j]['receipt']['object_identity'] != row['receipt']['object_identity']):
                raise FormatError('invalid comparison reference')
            row['comparison'] = rows[j]['comparison']
    return value
