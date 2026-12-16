"""Plays two instances of the engine (bot mode) against each other."""

import subprocess
import sys

BINARY = sys.argv[1] if len(sys.argv) > 1 else "./bin/breakthrough"


def start_bot(side: str) -> subprocess.Popen:
    return subprocess.Popen(
        [BINARY, "bot", side],
        stdin=subprocess.PIPE,
        stdout=subprocess.PIPE,
        stderr=subprocess.DEVNULL,
        text=True,
    )


white = start_bot("W")
black = start_bot("B")
players = [("White", white, black), ("Black", black, white)]

print("--- BOT vs BOT ---")

winner = None
moves = 0
try:
    while winner is None:
        for name, mover, opponent in players:
            move = mover.stdout.readline()
            if not move:
                winner = "Black" if name == "White" else "White"
                break

            moves += 1
            print(f"Move {moves:3} | {name}: {move.strip()}")
            try:
                opponent.stdin.write(move)
                opponent.stdin.flush()
            except BrokenPipeError:
                winner = name
                break
finally:
    for process in (white, black):
        process.kill()
        process.wait()

print(f"\nGame over: {winner} wins after {moves} moves.")