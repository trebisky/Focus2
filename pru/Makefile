# Experiments with assembly only PRU coding
#
# Tom Trebisky  12-22-2026

PRU_SWPKG = /usr/lib/ti/pru-software-support-package

CC = clpru
LD = lnkpru

CFLAGS = --include_path=$(PRU_SWPKG)/include

# ====================================================
# -V3 specifies the PRU in the am335x
# -z says compile options before this, linker options after

all:	focus.pru tester

focus.obj: focus.asm
	clpru -v3 -c focus.asm

# It didn't run right until I added the linker cmd script.
focus.pru: focus.obj
	lnkpru focus.obj tiny.cmd --entry_point=_start -o focus.pru
	strippru focus.pru
	dispru focus.pru >focus.dump

# =====================================
tester: tester.c
	cc -o tester tester.c

# Must be done as root for mmap
test:
	sudo ./tester

run:
	sudo ./tester r
	sudo ./tester

halt:
	sudo ./tester h
	sudo ./tester

count:
	sudo ./tester 0
	#sudo ./tester

rtest:
	echo "stop" > /sys/class/remoteproc/remoteproc1/state
	echo "start" > /sys/class/remoteproc/remoteproc1/state
	sudo ./tester

# =====================================
# Must be done as root
install: focus.pru
	sudo cp focus.pru /lib/firmware

# The start will reload firmware
start:
	echo "focus.pru" > /sys/class/remoteproc/remoteproc1/firmware
	echo "start" > /sys/class/remoteproc/remoteproc1/state
	cat /sys/class/remoteproc/remoteproc1/state

restart:
	echo "stop" > /sys/class/remoteproc/remoteproc1/state
	echo "start" > /sys/class/remoteproc/remoteproc1/state
	cat /sys/class/remoteproc/remoteproc1/state

stop:
	echo "stop" > /sys/class/remoteproc/remoteproc1/state

check:
	cat /sys/class/remoteproc/remoteproc1/state

clean:
	rm -f focus.obj focus.pru focus.dump tester
