CXX = g++
AR = ar
LD = g++
WINDRES = windres

INC = -I ../dependencies/glm/include -I ../dependencies/freeglut/include
CFLAGS = -Wall -std=c++20 -fPIC -m64 -fexceptions
RCFLAGS = 
RESINC = 
LIBDIR = 
LIB = -lglut
LDFLAGS = -m64

INC_DEBUG = $(INC)
CFLAGS_DEBUG = $(CFLAGS) -g -D_DEBUG
RESINC_DEBUG = $(RESINC)
RCFLAGS_DEBUG = $(RCFLAGS)
LIBDIR_DEBUG = $(LIBDIR)
LIB_DEBUG = $(LIB)
LDFLAGS_DEBUG = $(LDFLAGS)
OBJDIR_DEBUG = obj/Debug
DEP_DEBUG = 
OUT_DEBUG = bin/Debug/libengine.so

INC_RELEASE = $(INC)
CFLAGS_RELEASE = $(CFLAGS) -O2
RESINC_RELEASE = $(RESINC)
RCFLAGS_RELEASE = $(RCFLAGS)
LIBDIR_RELEASE = $(LIBDIR)
LIB_RELEASE = $(LIB)
LDFLAGS_RELEASE = $(LDFLAGS) -s
OBJDIR_RELEASE = obj/Release
DEP_RELEASE = 
OUT_RELEASE = bin/Release/libengine.so

OBJ_DEBUG = $(OBJDIR_DEBUG)/engine.o \
			$(OBJDIR_DEBUG)/Camera.o \
			$(OBJDIR_DEBUG)/Light.o \
			$(OBJDIR_DEBUG)/List.o \
			$(OBJDIR_DEBUG)/Material.o \
			$(OBJDIR_DEBUG)/Mesh.o \
			$(OBJDIR_DEBUG)/Node.o \
			$(OBJDIR_DEBUG)/Object.o \
			$(OBJDIR_DEBUG)/Texture.o \
			$(OBJDIR_DEBUG)/readData.o \
			$(OBJDIR_DEBUG)/OvoReader.o \
			$(OBJDIR_DEBUG)/keyValueStack.o \
			$(OBJDIR_DEBUG)/vertex.o

OBJ_RELEASE = $(OBJDIR_RELEASE)/engine.o \
			$(OBJDIR_RELEASE)/Camera.o \
			$(OBJDIR_RELEASE)/Light.o \
			$(OBJDIR_RELEASE)/List.o \
			$(OBJDIR_RELEASE)/Material.o \
			$(OBJDIR_RELEASE)/Mesh.o \
			$(OBJDIR_RELEASE)/Node.o \
			$(OBJDIR_RELEASE)/Object.o \
			$(OBJDIR_RELEASE)/Texture.o \
			$(OBJDIR_RELEASE)/readData.o \
			$(OBJDIR_RELEASE)/OvoReader.o \
			$(OBJDIR_RELEASE)/keyValueStack.o \
			$(OBJDIR_RELEASE)/vertex.o

all: debug release clean

clean: clean_debug clean_release

#REGOLE PER CREAZIONE FILE .o
$(OBJDIR_RELEASE)/%.o: %.cpp
	$(CXX) $(CFLAGS_RELEASE) $(INC_RELEASE) -c $^ -o $@

$(OBJDIR_DEBUG)/%.o: %.cpp
	$(CXX) $(CFLAGS_DEBUG) $(INC_DEBUG) -c $^ -o $@

#DEBUG
debug: before_debug out_debug after_debug

before_debug: 
	test -d bin/Debug || mkdir -p bin/Debug
	test -d $(OBJDIR_DEBUG) || mkdir -p $(OBJDIR_DEBUG)

out_debug: before_debug $(OBJ_DEBUG) $(DEP_DEBUG)
	$(LD) -shared $(LIBDIR_DEBUG) $(OBJ_DEBUG)  -o $(OUT_DEBUG) $(LDFLAGS_DEBUG) $(LIB_DEBUG)

after_debug: 

clean_debug: 
	rm -f $(OBJ_DEBUG) $(OUT_DEBUG)
	rm -rf bin/Debug
	rm -rf $(OBJDIR_DEBUG)

#RELEASE
release: before_release out_release after_release

before_release: 
	test -d bin/Release || mkdir -p bin/Release
	test -d $(OBJDIR_RELEASE) || mkdir -p $(OBJDIR_RELEASE)

out_release: before_release $(OBJ_RELEASE) $(DEP_RELEASE)
	$(LD) -shared $(LIBDIR_RELEASE) $(OBJ_RELEASE)  -o $(OUT_RELEASE) $(LDFLAGS_RELEASE) $(LIB_RELEASE)

after_release: 

clean_release: 
	rm -f $(OBJ_RELEASE) $(OUT_RELEASE)
	rm -rf bin/Release
	rm -rf $(OBJDIR_RELEASE)



.PHONY: before_debug after_debug clean_debug before_release after_release clean_release
