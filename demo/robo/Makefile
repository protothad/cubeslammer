# CXXFLAGS= -O3 -ffast-math -std=c++17 -march=x86-64 -Wall -fsigned-char -fno-rtti
CXXFLAGS= -g -O3 -ffast-math -std=c++17 -march=x86-64 -Wall -fsigned-char -fno-rtti

#set appropriate library includes
CLIENT_INCLUDES= -I../../include -I./ -I../../src/enet/include -I/usr/X11R6/include `sdl2-config --cflags`
CLIENT_LIBS= -lcubeslammer -L../../src/enet -lenet -L/usr/X11R6/lib -lX11 `sdl2-config --libs` -lSDL2_image -lSDL2_mixer -lz -lGL

#list of source code files to be compiled
CLIENT_OBJS= \
	robo.o \
        Robot.o \
        Scrap.o \
	MyGame.o

default: robo

clean:
	-$(RM) $(CLIENT_OBJS) robo

$(CLIENT_OBJS): CXXFLAGS += $(CLIENT_INCLUDES)

robo:	libenet $(CLIENT_OBJS)
	$(CXX) $(CXXFLAGS) -o robo $(CLIENT_OBJS) $(CLIENT_LIBS)

install: robo
	echo Just run it from this directory

libenet:
	$(MAKE) -C ../../src/enet

