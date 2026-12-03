APP_BIN=trix
OBJF = ./menu.o \
	./game.o \
	./main.o

prefix = /usr
LIBS=sdl SDL_ttf SDL_image

PACKAGES = $(LIBS)
CFLAGS += -g `pkg-config --cflags $(PACKAGES)`  -DLINUX

all: $(APP_BIN)

$(APP_BIN): $(OBJF)
	$(CC) $(OBJF) -o $(APP_BIN) `pkg-config --libs $(PACKAGES)` -g $(EXTRA_LIBS)

clean:
	rm -f $(OBJF) $(APP_BIN)

%.o : %.C
	$(CC) $(CFLAGS) -c $< -o $@

# EOF #

