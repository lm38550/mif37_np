.DEFAULT_GOAL := main


# ==================================================
# Détection plateforme
# ==================================================

ifeq ($(OS),Windows_NT)
    PLATFORM := WINDOWS
else
    UNAME := $(shell uname -s)

    ifeq ($(UNAME),Darwin)
        PLATFORM := MACOS
    else
        PLATFORM := LINUX
    endif
endif


# ==================================================
# Commandes
# ==================================================

ifeq ($(PLATFORM),WINDOWS)

    MKDIR = if not exist "$(1)" mkdir "$(1)"
    RM = del /Q
    RMDIR = rmdir /S /Q

else

    MKDIR = mkdir -p "$(1)"
    RM = rm -f
    RMDIR = rm -rf

endif


# ==================================================
# Compilateur
# ==================================================

CXX = g++

CXXFLAGS = -Wall -O2 -std=c++23
DEBUGFLAGS = -g

INCLUDES = -IBox2D/src -Isrc



# ==================================================
# Librairies
# ==================================================

ifeq ($(PLATFORM),WINDOWS)

MAIN_LIBS = \
	-LBox2D/lib/win32 \
	-lBox2D_d \
	-lIMGUI_d \
	-lGLFW_d \
	-lGLEW_d \
	-lopengl32 \
	-lgdi32 \
	-limm32

else ifeq ($(PLATFORM),LINUX)

MAIN_LIBS = \
	-LBox2D/lib/linux \
	-lBox2D_d \
	-lIMGUI_d \
	-lGLEW \
	-lglfw \
	-lGL \
	-lX11 \
	-lpthread \
	-ldl

else

MAIN_LIBS = \
	-LBox2D/lib/linux \
	-lBox2D_d \
	-lIMGUI_d \
	-L/opt/homebrew/lib -lGLEW -lglfw \
	-framework OpenGL \
	-framework Cocoa \
	-framework IOKit \
	-framework CoreVideo

endif



# ==================================================
# Wildcard récursif GNU Make
# ==================================================

rwildcard = $(foreach d,$(wildcard $(1)*),\
              $(call rwildcard,$(d)/,$(2)) \
              $(filter $(subst *,%,$(2)),$(d)))



# ==================================================
# IMGUI
# ==================================================

IMGUI_SRC = Box2D/src/imgui

IMGUI_OBJ = Box2D/obj/Release/imgui


IMGUI_CPP = $(wildcard $(IMGUI_SRC)/*.cpp)

IMGUI_O = $(patsubst \
	$(IMGUI_SRC)/%.cpp,\
	$(IMGUI_OBJ)/%.o,\
	$(IMGUI_CPP))


ifeq ($(PLATFORM),WINDOWS)
IMGUI_LIB = Box2D/lib/win32/libIMGUI_d.a
else
IMGUI_LIB = Box2D/lib/linux/libIMGUI_d.a
endif



# ==================================================
# BOX2D
# ==================================================

BOX_SRC = Box2D/src/Box2D

BOX_OBJ = Box2D/obj/Release/Box2D


BOX_CPP = $(call rwildcard,$(BOX_SRC)/,*.cpp)


BOX_O = $(patsubst \
	$(BOX_SRC)/%.cpp,\
	$(BOX_OBJ)/%.o,\
	$(BOX_CPP))


ifeq ($(PLATFORM),WINDOWS)
BOX_LIB = Box2D/lib/win32/libBox2D_d.a
else
BOX_LIB = Box2D/lib/linux/libBox2D_d.a
endif



# ==================================================
# Projet
# ==================================================

SRC = src

OBJ = obj/Debug


MAIN_CPP = $(call rwildcard,$(SRC)/,*.cpp)

MAIN_O = $(patsubst \
	$(SRC)/%.cpp,\
	$(OBJ)/%.o,\
	$(MAIN_CPP))



# ==================================================
# Règles IMGUI
# ==================================================

$(IMGUI_OBJ):
	$(call MKDIR,$@)


$(IMGUI_OBJ)/%.o: $(IMGUI_SRC)/%.cpp
	$(CXX) $(CXXFLAGS) $(INCLUDES) -DGLEW_STATIC -c "$<" -o "$@"


compile_imgui: $(IMGUI_OBJ) $(IMGUI_O)
	$(call MKDIR,$(dir $(IMGUI_LIB)))
	-$(RM) "$(IMGUI_LIB)"
	ar -rs "$(IMGUI_LIB)" $(IMGUI_O)



# ==================================================
# Règles BOX2D
# ==================================================

$(BOX_OBJ):
	$(call MKDIR,$@)


$(BOX_OBJ)/%.o: $(BOX_SRC)/%.cpp
	$(call MKDIR,$(dir $@))
	$(CXX) $(CXXFLAGS) $(INCLUDES) -c "$<" -o "$@"


compile_box2d: $(BOX_OBJ) $(BOX_O)
	$(call MKDIR,$(dir $(BOX_LIB)))
	-$(RM) "$(BOX_LIB)"
	ar -rs "$(BOX_LIB)" $(BOX_O)



# ==================================================
# Projet
# ==================================================

$(OBJ):
	$(call MKDIR,$@)


$(OBJ)/%.o: $(SRC)/%.cpp
	$(call MKDIR,$(dir $@))
	$(CXX) $(DEBUGFLAGS) $(CXXFLAGS) $(INCLUDES) -DGLEW_STATIC -c "$<" -o "$@"


main: $(MAIN_O)

    ifeq ($(PLATFORM),WINDOWS)
	    $(CXX) $(MAIN_O) $(MAIN_LIBS) -o TP_CONTROL_BIPED.exe
    else
	    $(CXX) $(MAIN_O) $(MAIN_LIBS) -o TP_CONTROL_BIPED.out
    endif




# ==================================================
# Installation
# ==================================================

install: compile_imgui compile_box2d
	@echo Compilation IMGUI + BOX2D terminee.



# ==================================================
# Nettoyage
# ==================================================

clean:
	$(RMDIR) obj
	$(RM) *.exe
	$(RM) *.out


superclean:
	$(RMDIR) obj
	$(RMDIR) Box2D\obj
	$(RM) *.exe
	$(RM) *.out