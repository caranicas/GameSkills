---
name: game-port-parity
description: Check gameplay behavior during an engine or language port by recording source inputs and outcomes, replaying them and tracing the first divergence.
---

# Compare gameplay across a port

Pick one observable flow, such as opening a gate, saving, reloading and crossing it. Record the source build, starting state, input sequence, simulation ticks and random seed where relevant. Run it in the original game. Capture the result of each action, the resulting state and the order of emitted events. Record intentional design changes separately.

Replay the same sequence in the port. Include one rejected or repeated action and continue playing after reload. For the gate, try using a key twice and check when listeners see the inventory change relative to the gate opening. A matching final frame can hide a duplicate event or a lost key.

At the first differing tick, compare the earliest differing value, its type and the event order. Check whether the recording discarded a distinction such as a missing field versus zero, or rounded a fractional timer. If randomness diverges with the same seed, compare the generator and the order of draws. Fix the first demonstrated difference, then replay the rest of the sequence.

Record which parts ran in each build. A replay with a stand-in save service can verify the save request. Exercise the real save, restart and reload path in the target build before claiming the player's progress survives a restart.
