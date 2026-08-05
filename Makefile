.DEFAULT_GOAL := main

# =========================
# Détection du système
# =========================

UNAME_S := $(shell uname -s)

ifeq ($(OS),Windows_NT)
    PLATFORM := WINDOWS
else ifeq ($(UNAME_S),Darwin)
    PLATFORM := MACOS
else ifeq ($(UNAME_S),Linux)
    PLATFORM := LINUX
else
    PLATFORM := UNKNOWN
endif


# =========================
# Compilateur
# =========================

CXX := g++

CXXFLAGS := -Wall -O2 -std=c++23
DEBUGFLAGS := -g

INCLUDES := -IBox2D/src -Isrc


# =========================
# Librairies
# =========================

MAIN_LIBS := -LBox2D/lib/linux -lBox2D_d -lIMGUI_d


ifeq ($(PLATFORM),MACOS)

    MAIN_LIBS += \
        -L/opt/homebrew/lib \
        -lGLEW \
        -lglfw \
        -framework OpenGL \
        -framework Cocoa \
        -framework IOKit \
        -framework CoreVideo

endif


ifeq ($(PLATFORM),LINUX)

    MAIN_LIBS += \
        -lGLEW \
        -lglfw \
        -lGL \
        -lX11 \
        -lpthread \
        -ldl

endif


ifeq ($(PLATFORM),WINDOWS)

    MAIN_LIBS := -LBox2D/lib/windows -lBox2D_d -lIMGUI_d \
        -lglew32 \
        -lglfw3 \
        -lopengl32 \
        -lgdi32

endif


# =========================
# IMGUI
# =========================

IMGUI_CPP_DIR := Box2D/src/imgui
IMGUI_O_DIR := Box2D/obj/Release/imgui

IMGUI_CPP := $(wildcard $(IMGUI_CPP_DIR)/*.cpp)
IMGUI_O := $(subst $(IMGUI_CPP_DIR),$(IMGUI_O_DIR),$(IMGUI_CPP:.cpp=.o))

IMGUI_AR := Box2D/lib/linux/libIMGUI_d.a


# =========================
# BOX2D
# =========================

BOX2D_CPP_DIR := Box2D/src/Box2D
BOX2D_O_DIR := Box2D/obj/Release/Box2D

BOX2D_CPP := $(shell find $(BOX2D_CPP_DIR) -iname '*.cpp')
BOX2D_O := $(subst $(BOX2D_CPP_DIR),$(BOX2D_O_DIR),$(BOX2D_CPP:.cpp=.o))

BOX2D_AR := Box2D/lib/linux/libBox2D_d.a


# =========================
# Projet
# =========================

MAIN_CPP_DIR := src
MAIN_O_DIR := obj/Debug

MAIN_CPP := $(shell find $(MAIN_CPP_DIR) -iname '*.cpp')
MAIN_O := $(subst $(MAIN_CPP_DIR),$(MAIN_O_DIR),$(MAIN_CPP:.cpp=.o))


# =========================
# Compilation IMGUI
# =========================

$(IMGUI_O_DIR):
	mkdir -p $@

$(IMGUI_O_DIR)/%.o: $(IMGUI_CPP_DIR)/%.cpp
	$(CXX) $(CXXFLAGS) $(INCLUDES) -c $< -o $@


compile_imgui: $(IMGUI_O_DIR) $(IMGUI_O)
	rm -f $(IMGUI_AR)
	ar -rs $(IMGUI_AR) $(IMGUI_O)


# =========================
# Compilation BOX2D
# =========================

$(BOX2D_O_DIR):
	mkdir -p $@
	mkdir -p $(shell find $(BOX2D_CPP_DIR) -type d | sed "s#$(BOX2D_CPP_DIR)#$(BOX2D_O_DIR)#")


$(BOX2D_O_DIR)/%.o: $(BOX2D_CPP_DIR)/%.cpp
	$(CXX) $(CXXFLAGS) -IBox2D/src -c $< -o $@


compile_box2d: $(BOX2D_O_DIR) $(BOX2D_O)
	rm -f $(BOX2D_AR)
	ar -rs $(BOX2D_AR) $(BOX2D_O)


# =========================
# Compilation projet
# =========================

$(MAIN_O_DIR):
	mkdir -p $@
	mkdir -p $@/Framework


$(MAIN_O_DIR)/%.o: $(MAIN_CPP_DIR)/%.cpp | $(MAIN_O_DIR)
	$(CXX) $(DEBUGFLAGS) $(CXXFLAGS) $(INCLUDES) -DGLEW_STATIC -c $< -o $@
	

main: $(MAIN_O)
	$(CXX) $(MAIN_O) $(MAIN_LIBS) -o TP_CONTROL_BIPED.out


# =========================
# Installation
# =========================

install: compile_imgui compile_box2d
	@echo "Compilation IMGUI et BOX2D terminée."


# =========================
# Nettoyage
# =========================

clean:
	rm -rf obj *.out imgui.ini


superclean: clean
	rm -rf Box2D/obj