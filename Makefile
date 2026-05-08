.PHONY: all build install-widget clean

all: build install-widget

build:
	mkdir -p build
	cd build && cmake .. && make
	mkdir -p org.kde.koctask/contents/bin
	cp build/task org.kde.koctask/contents/bin/task
	chmod +x org.kde.koctask/contents/bin/task
	@echo "Binary updated in org.kde.koctask/contents/bin/task"

install-widget:
	-kpackagetool6 -t Plasma/Applet --remove org.kde.koctask
	kpackagetool6 -t Plasma/Applet --install org.kde.koctask
	@echo "--- Verifikasi Instalasi ---"
	kpackagetool6 -t Plasma/Applet --list | grep koctask


clean:
	rm -rf build
