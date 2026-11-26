#!/usr/bin/env python3
"""Check the practice problems: every stub must FAIL its tests, every sample answer must PASS.
   python3 examples/tools/check_problems.py            all chapters
   python3 examples/tools/check_problems.py 12 14      only these chapters
   C problems (solve.c) build with gcc -std=c17; C++ problems (solve.cpp) with g++ -std=c++17, no exceptions, no RTTI.
   A C++ problem whose task is in problem.hpp has its completed header in answers/<problem>.hpp: the answer is built
   with it included first, so the include guard skips the stub's header."""
import glob, os, subprocess, sys, tempfile
EX = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
CC = ['gcc', '-std=c17', '-Wall', '-Wextra', '-Werror', '-O1', '-fsanitize=address,undefined']
CXX = ['g++', '-std=c++17', '-Wall', '-Wextra', '-Werror', '-O1', '-fno-exceptions', '-fno-rtti', '-pthread', '-fsanitize=address,undefined']
only = {f'ch{int(a):02d}' for a in sys.argv[1:]}
bad = 0
for d in sorted(glob.glob(os.path.join(EX, 'problems', 'ch*', 'P*_*'))):
    ch = os.path.basename(os.path.dirname(d))
    if only and ch not in only: continue
    name = os.path.basename(d); adir = os.path.join(os.path.dirname(d), 'answers')
    cpp = os.path.exists(os.path.join(d, 'solve.cpp'))
    ext = '.cpp' if cpp else '.c'
    hdr = os.path.join(adir, name + '.hpp')
    for label, src, want in (('stub', os.path.join(d, 'solve' + ext), 1), ('answer', os.path.join(adir, name + ext), 0)):
        exe = os.path.join(tempfile.gettempdir(), 'pb_' + name)
        cmd = (CXX if cpp else CC) + ['-I', d]
        if label == 'answer' and cpp and os.path.exists(hdr): cmd += ['-include', hdr]
        cmd += [os.path.join(d, 'test' + ext), src, '-o', exe] + ([] if cpp else ['-lm'])
        c = subprocess.run(cmd, capture_output=True, text=True)
        if c.returncode:
            if want == 1 and cpp:                       # a C++ stub may simply not compile yet: that counts as failing
                print(f'{name:28s} {label:6s} ok: does not compile yet'); continue
            print(f'{name} {label}: BUILD ERROR\n{c.stderr[:400]}'); bad += 1; continue
        r = subprocess.run([exe], capture_output=True, text=True)
        ok = (r.returncode != 0) == (want == 1)
        last = (r.stdout.strip().splitlines() or ['(no output)'])[-1]
        print(f"{name:28s} {label:6s} {'ok' if ok else 'UNEXPECTED'}: {last}")
        bad += not ok
print('problems check:', 'all good' if bad == 0 else f'{bad} problem(s)')
sys.exit(1 if bad else 0)
