# Project Overview

## Purpose

Padma Bridge 3D Driving Simulator is an offline, procedural OpenGL lab
demonstration. The player starts on a divided highway, starts the engine,
drives to a toll booth, stops and pays, then crosses a stylized bridge and
reaches a destination.

## Architecture

`Simulation` owns the non-rendering game state and updates the player,
traffic, toll, damage, fuel, and mission progress. `Renderer` draws the
world and HUD using fixed-function OpenGL. `main.cpp` wires FreeGLUT input,
resize, display, timer, and mouse callbacks. Tests compile the simulation
without opening a graphics window.

## Build and verification

Use `make` and `make test`, or the CMake commands in the root README. Tests
cover acceleration, braking, speed limits, toll payment idempotency and
insufficient balance, barrier blocking/opening, fuel, collision damage,
road-boundary response, and pause behavior.

## Scope notes

World units approximate meters. The rendered bridge is repeated stylized
geometry and the default demo route is intentionally shortened. The
simulation is educational rather than a real vehicle or official toll
calculator. See `PROGRESS.md` for implemented and deferred features.
