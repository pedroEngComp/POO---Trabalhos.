JAVAC = javac
JAVA  = java

BIN_DIR = bin
SOURCES = domain/*.java enumerations/*.java utils/*.java main/*.java
MAIN_CLASS = main.Main

.PHONY: all run clean
.NOTPARALLEL:

all:
	rm -rf $(BIN_DIR)
	mkdir -p $(BIN_DIR)
	$(JAVAC) -d $(BIN_DIR) $(SOURCES)

run: all
	cd .. && $(JAVA) -cp src/$(BIN_DIR) $(MAIN_CLASS)

clean:
	rm -rf bin
	rm -f relatadiados.txt relatcancelados.txt \
	      relatcompromissos.txt relatconfirmados.txt
