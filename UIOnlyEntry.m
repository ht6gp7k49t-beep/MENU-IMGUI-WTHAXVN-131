// UI-only entry point.
// This file does not install hooks, read game memory, use offsets, or attach gestures.

#import <UIKit/UIKit.h>
#import "FileKoRac/ImGuiLoad.h"

@interface UIOnlyEntry : NSObject
@end

@implementation UIOnlyEntry

+ (void)load
{
    dispatch_async(dispatch_get_main_queue(), ^{
        [[ImGuiLoad share] show];
    });
}

@end
