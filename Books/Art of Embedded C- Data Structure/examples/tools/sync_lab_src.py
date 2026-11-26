#!/usr/bin/env python3
"""Copy the host-tested C files of each chapter into its lab sketch (lab/src/) and its project sketch.

The Arduino IDE compiles only the files inside a sketch folder, so every sketch keeps copies.
    python3 examples/tools/sync_lab_src.py           copy the files
    python3 examples/tools/sync_lab_src.py --check   only report copies that differ
"""
import filecmp, os, shutil, sys

HERE = os.path.dirname(os.path.abspath(__file__))
EX = os.path.dirname(HERE)
COPIES = {                                 # chapter folder -> {sketch src folder: files}
    "ch01_cost": {"lab/src": ["costs.c", "costs.h", "contrast.c", "contrast.h"]},
    "ch12_graphs": {"lab/src": ["graphs.c", "graphs.h", "contrast.c", "contrast.h", "hashcrc.c", "hashcrc.h", "crc16_table.c"],
                    "project_mesh/gateway/src": ["graphs.c", "graphs.h"]},
    "ch04_shared": {"lab/src": ["shared.c", "shared.h", "shared_cfg.h", "contrast.c", "contrast.h"],
                    "lab/pc": ["irq_model.c", "irq_model.h"],
                    "project_shared/gateway/src": ["shared.c", "shared.h", "shared_cfg.h"],
                    "project_shared/host": ["irq_model.c", "irq_model.h"]},
    "ch06_stacks": {"lab/src": ["stacks.c", "stacks.h", "contrast.c", "contrast.h"],
                    "project_settings/gateway/src": ["stacks.c", "stacks.h"]},
    "ch05_rings": {"lab/src": ["rings.c", "rings.h", "contrast.c", "contrast.h"],
                   "project_rx/gateway/src": ["rings.c", "rings.h"]},
    "ch03_arrays": {"lab/src": ["arrays.c", "arrays.h", "contrast.c", "contrast.h", "ntc_table.c", "ntc_float.c", "ntc_float.h", "ntc_pow2_table.h", "ntc_datasheet.c", "ntc_datasheet.h"],
                    "project_thermo/thermo/src": ["arrays.c", "arrays.h", "ntc_table.c"]},
    "ch02_bits": {"lab/src": ["bits.c", "bits.h", "contrast.c", "contrast.h"],
                  "project_heard/gateway/src": ["bits.c", "bits.h"]},
    "ch07_lists": {"lab/src": ["lists.c", "lists.h", "contrast.c", "contrast.h"],
                   "project_pool/gateway/src": ["lists.c", "lists.h"]},
    "ch08_hash": {"lab/src": ["hashcrc.c", "hashcrc.h", "crc16_table.c", "contrast.c", "contrast.h"],
                  "project_frontend/gateway/src": ["hashcrc.c", "hashcrc.h", "crc16_table.c"]},
    "ch09_heaps": {"lab/src": ["heap.c", "heap.h", "contrast.c", "contrast.h"],
                   "project_timers/gateway/src": ["heap.c", "heap.h"]},
    "ch10_trees": {"lab/src": ["bst.c", "bst.h", "contrast.c", "contrast.h"],
                   "project_console/gateway/src": ["bst.c", "bst.h"]},
    "ch11_stats": {"lab/src": ["stats.c", "stats.h", "contrast.c", "contrast.h"],
                   "project_stats/gateway/src": ["stats.c", "stats.h"]},
}

# Chapter 13: the joined gateway keeps copies of the libraries of Chapters 2 to 12
for _ch, _files in {"ch02_bits": ["bits.c", "bits.h"], "ch03_arrays": ["arrays.c", "arrays.h", "ntc_table.c"],
                    "ch04_shared": ["shared.c", "shared.h", "shared_cfg.h"], "ch05_rings": ["rings.c", "rings.h"],
                    "ch06_stacks": ["stacks.c", "stacks.h"], "ch07_lists": ["lists.c", "lists.h"],
                    "ch08_hash": ["hashcrc.c", "hashcrc.h", "crc16_table.c"], "ch09_heaps": ["heap.c", "heap.h"],
                    "ch10_trees": ["bst.c", "bst.h"], "ch11_stats": ["stats.c", "stats.h"], "ch12_graphs": ["graphs.c", "graphs.h"]}.items():
    COPIES.setdefault(_ch, {})["../ch13_gateway/gateway/src"] = _files
COPIES["ch04_shared"]["../ch13_gateway/host"] = ["irq_model.c", "irq_model.h"]

def pairs():
    for ch, dests in COPIES.items():
        for d, files in dests.items():
            for f in files:
                yield os.path.join(EX, ch, f), os.path.join(EX, ch, d, f)

def main():
    check = "--check" in sys.argv
    bad = 0
    for src, dst in pairs():
        if os.path.exists(dst) and filecmp.cmp(src, dst, shallow=False):
            continue
        if check:
            print("differs:", os.path.relpath(dst, EX)); bad += 1
        else:
            shutil.copy2(src, dst); print("copied:", os.path.relpath(dst, EX))
    if check and bad == 0:
        print("all sketch copies are up to date")
    sys.exit(1 if bad else 0)

if __name__ == "__main__":
    main()
