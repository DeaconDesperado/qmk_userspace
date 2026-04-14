KEYBOARD := neo/neoergo_trimode
KEYMAP := deacondesperado

.PHONY: build flash clean

build:
	qmk compile -kb $(KEYBOARD) -km $(KEYMAP) --parallel 0

flash:
	qmk flash -kb $(KEYBOARD) -km $(KEYMAP)

clean:
	qmk clean
