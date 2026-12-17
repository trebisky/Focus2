# Focus2

This is software to run a stepper motor based camera focus rail.

This is an update (in 2026) of my Focus1 repository.
That work was done back in 2015 and runs on a very out
of date BBB with Angstron Linux.  This project aims to
get it all working again, still on a BBB, but running
the latest Debian (currently Debian 13 "trixie"

The purpose of the rail is to automate the taking of a series of
images that will then be used in "focus stacking".
Typically I am doing photomacrography with fields of view
from 3mm to 30mm on a full frame sensor.

-------

The front end is a web based GUI implemented using node.js
The machine that handles the user interface need only have a
browser and no special software need be installed.

I use the PRU to generate the pulses to move the stepper motor.
That code is written in assembly and will find its way here
eventually

====================

- gui.js - is the top level gui in the final application
- pru_eblink - is a directory holding the PRU code and test fixtures
- pasm - the PRU assembler
- node-pru - the "pru" module for node.js with my hacks added
