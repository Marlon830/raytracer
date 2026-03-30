#!/usr/bin/env python3
##
## EPITECH PROJECT, 2024
## B-MAT-400-MPL-4-1-204ducks-marlon.pegahi
## File description:
## fonctionnal_tests.py
##

import subprocess
import sys

exit_code = 0

def test_program(program, arguments, expected_output, test_name):
    global exit_code

    try:
        result = subprocess.run(["./" + program] + arguments, capture_output=True, text=True)

        if result.stdout == expected_output:
            print("Test " + test_name + " \033[92mpassed!\033[0m")
        else:
            print("Test " + test_name + " \033[91mfailed.\033[0m Expected output:")
            print(expected_output)
            print("Actual output:")
            print(result.stdout)
            exit_code = 84
    except FileNotFoundError:
        print("Error: Program '" + program + "' not found.")

if __name__ == "__main__":
    if len(sys.argv) > 1:
        program = sys.argv[1]
        test_program(program, ["tests/scene1.cfg"], open('tests/scene1.ppm', 'r').read(), "1")
        test_program(program, ["tests/scene2.cfg"], open('tests/scene2.ppm', 'r').read(), "2")
        test_program(program, ["tests/scene3.cfg"], open('tests/scene3.ppm', 'r').read(), "3")
        test_program(program, ["tests/scene4.cfg"], open('tests/scene4.ppm', 'r').read(), "4")
        test_program(program, ["tests/scene5.cfg"], open('tests/scene5.ppm', 'r').read(), "5")
    else:
        print("Usage: python tests.py {program_name}.")
    sys.exit(exit_code)
