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

====================

The original code was done using node.js (javascript) along with
socket.io.  It has become clear than in 2026 this way of doing
things is a hopeless battle paddling against a strong current.

So after a bit of work, I am abandoning all of that.
You can find (for the time being, until I delete it all)
a start to that effort in the Javascript directory.

====================

1. Javascript - the old hopeless javascript mess
