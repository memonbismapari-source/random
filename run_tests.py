"""Run secure_records against the generated .bin fixtures.
Run from the VS Code terminal: python run_tests.py
"""
from pathlib import Path
import subprocess
import os
import sys

exe = Path('secure_records.exe' if os.name == 'nt' else './secure_records')
if not exe.exists():
    print('ERROR: Compile secure_records.c first (instructions in chat).')
    sys.exit(1)

cases = [
    ('EC01 valid length/count', 'valid.bin', 0, 'Record 1 tag='),
    ('EC02 minimum length', 'length_zero.bin', 0, 'length=0 count=1'),
    ('EC03 maximum length/count', 'length_max.bin', 0, 'length=12 count=12'),
    ('EC04 negative length', 'length_negative.bin', 1, 'invalid length or count'),
    ('EC05 length too large', 'length_too_large.bin', 1, 'invalid length or count'),
    ('EC06 division by zero rejected', 'count_zero.bin', 1, 'invalid length or count'),
    ('EC07 negative count', 'count_negative.bin', 1, 'invalid length or count'),
    ('EC08 count too large', 'count_too_large.bin', 1, 'invalid length or count'),
    ('EXT01 extreme integer', 'extreme_int.bin', 1, 'invalid length or count'),
    ('LT01 empty file', 'empty.bin', 0, ''),
    ('LT02 one record', 'valid.bin', 0, 'Record 1 tag='),
    ('LT03 two records', 'two_records.bin', 0, 'Record 2 tag='),
    ('LT04 100 records', 'hundred_records.bin', 0, 'Record 100 tag='),
    ('LT05 partial record', 'partial.bin', 1, 'Incomplete record'),
]

failures = 0
print('SECURE BINARY RECORD PROCESSOR — DYNAMIC TEST RESULTS')
print('-' * 66)
for name, filename, expected_exit, marker in cases:
    result = subprocess.run([str(exe.resolve()), filename], capture_output=True, text=True)
    output = result.stdout + result.stderr
    ok = result.returncode == expected_exit and marker in output
    print(f'{name:<39} {"PASS" if ok else "FAIL"} (exit {result.returncode})')
    failures += not ok
print('-' * 66)
print(f'Passed: {len(cases)-failures}/{len(cases)}')
if failures:
    sys.exit(1)
