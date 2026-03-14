#!/usr/bin/env python3
"""
parser.py — parses pytest -v output and writes a JSON result.
Used by run_script.sh after running task_tests.py.
"""

import sys
import re
import json


def parse_pytest_output(text: str) -> dict:
    results = {}
    # Match lines like:  test_foo PASSED  or  test_foo FAILED
    pattern = re.compile(r"(test_\w+)\s+(PASSED|FAILED|ERROR)")
    for m in pattern.finditer(text):
        results[m.group(1)] = m.group(2)

    passed = [k for k, v in results.items() if v == "PASSED"]
    failed = [k for k, v in results.items() if v in ("FAILED", "ERROR")]

    return {
        "passed": passed,
        "failed": failed,
        "total":  len(results),
    }


if __name__ == "__main__":
    raw = sys.stdin.read()
    out = parse_pytest_output(raw)
    print(json.dumps(out, indent=2))
