ARCHS = arm64 
FINALPACKAGE = 1
FOR_RELEASE = 1
WARNINGS = 1
GO_EASY_ON_ME = 1

include $(THEOS)/makefiles/common.mk

TWEAK_NAME = fluck

fluck_FRAMEWORKS = UIKit Foundation Metal MetalKit
fluck_CCFLAGS = -fno-rtti -fvisibility=hidden -DNDEBUG -std=c++11
fluck_CFLAGS = -fobjc-arc -Wno-deprecated-declarations -Wno-unused-variable -Wno-unused-value
fluck_FILES = UIOnlyEntry.m FileKoRac/ImGuiLoad.m imguidraw.mm IMGUI/imgui.cpp IMGUI/imgui_draw.cpp IMGUI/imgui_tables.cpp IMGUI/imgui_widgets.cpp IMGUI/imgui_tricks.cpp IMGUI/imgui_impl_metal.mm
fluck_RESOURCE_DIRS = Assets
include $(THEOS_MAKE_PATH)/tweak.mk
