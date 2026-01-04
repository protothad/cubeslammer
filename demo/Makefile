# CXXFLAGS= -O3 -ffast-math -std=c++17 -march=x86-64 -Wall -fsigned-char -fno-rtti
CXXFLAGS= -g -O3 -ffast-math -std=c++17 -march=x86-64 -Wall -fsigned-char -fno-rtti

#set appropriate library includes
CLIENT_INCLUDES= -I../include -Ifps -Ienet/include -I/usr/X11R6/include `sdl2-config --cflags`
CLIENT_LIBS= -lcubeslammer -Lenet -lenet -L/usr/X11R6/lib -lX11 `sdl2-config --libs` -lSDL2_image -lSDL2_mixer -lz -lGL

#list of source code files to be compiled
CLIENT_OBJS= \
	fps/fpsgame.o \
	fps/MyGame.o

default: fpsgame

clean:
	-$(RM) -r $(CLIENT_OBJS) fpsgame

$(CLIENT_OBJS): CXXFLAGS += $(CLIENT_INCLUDES)

fpsgame:	libenet $(CLIENT_OBJS)
	$(CXX) $(CXXFLAGS) -o fpsgame $(CLIENT_OBJS) $(CLIENT_LIBS)

install: fpsgame
	cp fpsgame ../

enet/libenet.a:
	$(MAKE) -C enet
libenet: enet/libenet.a
