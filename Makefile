ARCHS = arm64 
FINALPACKAGE = 1
FOR_RELEASE = 1
WARNINGS = 1
GO_EASY_ON_ME = 1

include $(THEOS)/makefiles/common.mk

TWEAK_NAME = fluck

fluck_FRAMEWORKS = UIKit Accelerate Foundation QuartzCore CoreGraphics AudioToolbox CoreText Metal MobileCoreServices Security SystemConfiguration IOKit CoreTelephony CoreImage CFNetwork AdSupport AVFoundation
fluck_CCFLAGS = -fno-rtti -fvisibility=hidden -DNDEBUG -std=c++11
fluck_CFLAGS = -fobjc-arc -Wno-deprecated-declarations -Wno-unused-variable -Wno-unused-value -DHAVE_INTTYPES_H -DHAVE_PKCRYPT -DHAVE_STDINT_H -DHAVE_WZAES -DHAVE_ZLIB
fluck_LDFLAGS += -lresolv -lz -liconv lib/libdaubuoi.a lib/libmonostring.a
fluck_FILES = imguidraw.mm $(wildcard FileKoRac/*.mm) $(wildcard FileKoRac/*.m) $(wildcard FileRac/*.m) $(wildcard FileRac/*.mm) $(wildcard IMGUI/*.cpp) $(wildcard IMGUI/*.mm)
fluck_LOGOS_DEFAULT_GENERATOR = internal
include $(THEOS_MAKE_PATH)/tweak.mk
