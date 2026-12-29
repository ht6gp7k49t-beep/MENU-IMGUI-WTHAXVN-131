// ============================================================================
//  imguidraw.mm   -   UI ONLY  (LavenderUI skin)
//
//  ImGuiDrawView renderer with the same public methods (+showChange:, -load)
//  used by the UI-only loader.
//
//  This file contains NO hooks, NO patches, NO offsets and NO game logic.
//  The pages below only edit placeholder variables - rename the labels, and
//  add your own code where you read those variables.
//
//  Needs LavenderUI.h in the same folder as this file.
// ============================================================================
#import "FileKoRac/ImGuiDrawView.h"
#import <Metal/Metal.h>
#import <MetalKit/MetalKit.h>
#import <UIKit/UIKit.h>
#include "IMGUI/imgui.h"
#include "IMGUI/imgui_impl_metal.h"
#import "FileKoRac/hoves.h"          // embedded font (font_compressed_data)
#include "LavenderUI.h"

static bool MenDeal = true;          // menu visible? (+showChange: sets it)

static NSString *CardAssetPath(NSString *name)
{
    NSString *filename = [name stringByAppendingPathExtension:@"jpg"];
    NSArray<NSString *> *candidates = @[
        [[NSBundle mainBundle] pathForResource:name ofType:@"jpg"] ?: @"",
        [[NSBundle bundleForClass:[ImGuiDrawView class]] pathForResource:name ofType:@"jpg"] ?: @"",
        [@"/Library/MobileSubstrate/DynamicLibraries/Assets" stringByAppendingPathComponent:filename],
        [@"/Library/Application Support/fluck/Assets" stringByAppendingPathComponent:filename],
        [@"/Library/MobileSubstrate/DynamicLibraries" stringByAppendingPathComponent:filename]
    ];

    NSFileManager *fm = [NSFileManager defaultManager];
    for (NSString *path in candidates) {
        if (path.length > 0 && [fm fileExistsAtPath:path]) return path;
    }
    return nil;
}

// ----------------------------------------------------------------------------
//  PAGES  -  edit labels / add your own widgets here
//  tab 0 = home, tabs 1..5 = rail icons 2..6
// ----------------------------------------------------------------------------
static void LavenderPages(bool* open) {
    using namespace LUI;
    static bool  chk[12] = {false};
    static bool  tog[6]  = {false};
    static float sl[4]   = {14.3f, 50.0f, 1.3f, 0.0f};
    static int   dd[4]   = {0, 0, 0, 0};
    static char  nameBuf[32] = "";
    static const char* listA[] = {"[ DEFAULT ] OPTION", "[ OPTION TWO ]", "[ OPTION THREE ]"};
    static const char* listB[] = {"EVERYONE", "ONLY ENEMIES", "ONLY ALLIES"};
    static Texture noPic;

    if (Begin(open)) {
        switch (cfg().tab) {

        // ------------------------------------------------------------ HOME
        case 0: {
            HomeInfo info;
            HomeBegin(info);                                   // greeting + banner + 4 cards
            float full = ImGui::GetContentRegionAvail().x;
            float w1 = full * 0.60f;
            BigSwitch("ON  SWITCH", "OFF SWITCH", &tog[0], w1);
            SameLine();
            ImageButton("PICTURE BUTTON", noPic, full - w1 - S(8), S(44));
            float h1 = ColW(2);
            InputPill("ENTER TEXT", "##name", nameBuf, sizeof(nameBuf), h1);
            SameLine();
            Dropdown(nullptr, "home_dd", &dd[0], listB, 3, h1);
            SliderRow("SLIDER LABEL", &sl[2], 0.5f, 6.0f, "%.1f");
            HomeEnd();
        } break;

        // ------------------------------------------------------------ TAB 1
        case 1: {
            Page("PAGE TITLE ONE", 1);
            float c2 = ColW(2);
            ActionTile("ACTION ONE", "short description", true,  c2);
            SameLine();
            ActionTile("ACTION TWO", "short description", false, c2);
            Check("OPTION A", "SMALL HINT TEXT", &chk[0], c2);
            SameLine();
            Check("OPTION B", "SMALL HINT TEXT", &chk[1], c2);
            Check("OPTION C", "SMALL HINT TEXT", &chk[2], c2);
            SameLine();
            Check("OPTION D", "SMALL HINT TEXT", &chk[3], c2);
            Dropdown("DROPDOWN CAPTION ONE", "dd_a", &dd[1], listA, 3);
            Dropdown("DROPDOWN CAPTION TWO", "dd_b", &dd[2], listB, 3);
            EndPage();
        } break;

        // ------------------------------------------------------------ TAB 2
        case 2: {
            Page("PAGE TITLE TWO", 2);
            float c2 = ColW(2);
            BigToggle("MAIN TOGGLE", &tog[1], c2);
            SameLine();
            Check("OPTION E", "SMALL HINT TEXT", &chk[4], c2);
            Check("SKILL 1", "HINT", &chk[5], ColW(3));
            SameLine();
            Check("SKILL 2", "HINT", &chk[6], ColW(3));
            SameLine();
            Check("SKILL 3", "HINT", &chk[7], ColW(3));
            Dropdown(nullptr, "dd_c", &dd[3], listB, 3);
            SliderRow("SLIDER ONE", &sl[0], 0.0f, 20.0f);
            SliderRow("SLIDER TWO", &sl[1], 0.0f, 100.0f);
            EndPage();
        } break;

        // ------------------------------------------------------------ TAB 3
        case 3: {
            Page("PAGE TITLE THREE", 3);
            float c2 = ColW(2);
            ActionTile("ACTION THREE", "short description", true,  c2);
            SameLine();
            ActionTile("ACTION FOUR",  "short description", false, c2);
            BigToggle("WIDE TOGGLE", &tog[2], c2);
            SameLine();
            Check("OFF CHECK", "SMALL HINT TEXT", &chk[8], c2);
            static int sel = 0;
            for (int i = 0; i < 8; ++i) {
                char id[16]; snprintf(id, sizeof(id), "tile%d", i);
                if (ImageTile(id, noPic, sel == i, S(64))) sel = i;
                if (i % 4 != 3) SameLine();
            }
            EndPage();
        } break;

        // ------------------------------------------------------------ TAB 4
        case 4: {
            Page("PAGE TITLE FOUR", 4);
            ActionTile("FULL WIDTH ACTION", "short description about it", true);
            ActionTile("SECOND FULL WIDTH", "short description about it", true);
            float c2 = ColW(2);
            ActionTile("HALF ONE", "short text", false, c2);
            SameLine();
            ActionTile("HALF TWO", "short text", false, c2);
            Dropdown(nullptr, "dd_d", &dd[0], listA, 3);
            EndPage();
        } break;

        // ------------------------------------------------------------ TAB 5
        case 5: {
            Page("PAGE TITLE FIVE", 5);
            float c2 = ColW(2);
            Switch("SWITCH ONE", &tog[3], c2);
            SameLine();
            Switch("SWITCH TWO", &tog[4], c2);
            Caption("HINT LINE UNDER THE SWITCHES ?");
            SliderRow("VALUE A", &sl[0], 0.0f, 2000.0f, "%.1f");
            SliderRow("VALUE B", &sl[1], 0.0f, 2000.0f, "%.1f");
            SliderRow("VALUE C", &sl[3], 0.0f, 2000.0f, "%.1f");
            EndPage();
        } break;
        }
    }
    End();
}


// ----------------------------------------------------------------------------
//  Metal / touch plumbing
// ----------------------------------------------------------------------------
@interface ImGuiDrawView () <MTKViewDelegate>
@property (nonatomic, strong) id <MTLDevice> device;
@property (nonatomic, strong) id <MTLCommandQueue> commandQueue;
@end

@implementation ImGuiDrawView

- (instancetype)initWithNibName:(nullable NSString *)nibNameOrNil bundle:(nullable NSBundle *)nibBundleOrNil
{
    self = [super initWithNibName:nibNameOrNil bundle:nibBundleOrNil];

    _device = MTLCreateSystemDefaultDevice();
    _commandQueue = [_device newCommandQueue];
    if (!self.device) abort();

    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGuiIO& io = ImGui::GetIO();
    io.IniFilename = nullptr;                 // do not write imgui.ini
    ImGui::StyleColorsClassic();

    // one font, baked twice: 40px for normal text, 72px for big headings
    ImFont* fontSmall = io.Fonts->AddFontFromMemoryCompressedTTF((void*)font_compressed_data, font_compressed_size, 40.0f, NULL, io.Fonts->GetGlyphRangesVietnamese());
    ImFont* fontLarge = io.Fonts->AddFontFromMemoryCompressedTTF((void*)font_compressed_data, font_compressed_size, 72.0f, NULL, io.Fonts->GetGlyphRangesVietnamese());

    LUI::Config& c = LUI::cfg();
    c.fontRegular   = fontSmall;
    c.fontBold      = fontSmall;
    c.fontBoldLarge = fontLarge;
    c.version       = "VERSION 1.0";          // text in the pill, top right
    c.brand         = "YOUR MENU";            // caption under the picture
    const char *cardNames[4] = {"card1", "card2", "card3", "card4"};
    for (int i = 0; i < 4; ++i) {
        NSString *path = CardAssetPath([NSString stringWithUTF8String:cardNames[i]]);
        if (path) c.card[i] = LUI::LoadTextureFromFile(_device, path);
    }
    c.cardTitle[0] = "XMAS DEMON";
    c.cardLine1[0] = "WEAPON SKIN";
    c.cardLine2[0] = "HOLIDAY COLLECTION";
    c.cardTitle[1] = "LEADERBOARD";
    c.cardLine1[1] = "WEEKLY RANKING";
    c.cardLine2[1] = "WHO IS RANK 1?";
    c.cardTitle[2] = "VIP PACKAGE";
    c.cardLine1[2] = "COMMUNITY ACCESS";
    c.cardLine2[2] = "NOW AVAILABLE";
    c.cardTitle[3] = "RANKING SYSTEM";
    c.cardLine1[3] = "COMPETITIVE MODE";
    c.cardLine2[3] = "READY FOR A CHALLENGE?";
    // pictures (optional) - see LUI::LoadTextureFromFile in LavenderUI.h, e.g.
    //   c.hero[1] = LUI::LoadTextureFromFile(_device, path);

    ImGui_ImplMetal_Init(_device);
    return self;
}

+ (void)showChange:(BOOL)open
{
    MenDeal = open;
}

- (MTKView *)mtkView
{
    return (MTKView *)self.view;
}

- (void)loadView
{
    CGFloat w = [UIApplication sharedApplication].windows[0].rootViewController.view.frame.size.width;
    CGFloat h = [UIApplication sharedApplication].windows[0].rootViewController.view.frame.size.height;
    self.view = [[MTKView alloc] initWithFrame:CGRectMake(0, 0, w, h)];
    [self load];
}

- (void)load
{
}

- (void)viewDidLoad
{
    [super viewDidLoad];
    self.mtkView.device = self.device;
    self.mtkView.delegate = self;
    self.mtkView.clearColor = MTLClearColorMake(0, 0, 0, 0);
    self.mtkView.backgroundColor = [UIColor colorWithRed:0 green:0 blue:0 alpha:0];
    self.mtkView.clipsToBounds = YES;
}

#pragma mark - Interaction

- (void)updateIOWithTouchEvent:(UIEvent *)event
{
    UITouch *anyTouch = event.allTouches.anyObject;
    CGPoint touchLocation = [anyTouch locationInView:self.view];
    ImGuiIO &io = ImGui::GetIO();
    io.MousePos = ImVec2(touchLocation.x, touchLocation.y);

    BOOL hasActiveTouch = NO;
    for (UITouch *touch in event.allTouches)
    {
        if (touch.phase != UITouchPhaseEnded && touch.phase != UITouchPhaseCancelled)
        {
            hasActiveTouch = YES;
            break;
        }
    }
    io.MouseDown[0] = hasActiveTouch;
}

- (void)touchesBegan:(NSSet<UITouch *> *)touches withEvent:(UIEvent *)event     { [self updateIOWithTouchEvent:event]; }
- (void)touchesMoved:(NSSet<UITouch *> *)touches withEvent:(UIEvent *)event     { [self updateIOWithTouchEvent:event]; }
- (void)touchesCancelled:(NSSet<UITouch *> *)touches withEvent:(UIEvent *)event { [self updateIOWithTouchEvent:event]; }
- (void)touchesEnded:(NSSet<UITouch *> *)touches withEvent:(UIEvent *)event     { [self updateIOWithTouchEvent:event]; }

#pragma mark - MTKViewDelegate

- (void)drawInMTKView:(MTKView*)view
{
    ImGuiIO& io = ImGui::GetIO();
    io.DisplaySize.x = view.bounds.size.width;
    io.DisplaySize.y = view.bounds.size.height;

    CGFloat framebufferScale = view.window.screen.scale ?: UIScreen.mainScreen.scale;
    io.DisplayFramebufferScale = ImVec2(framebufferScale, framebufferScale);
    io.DeltaTime = 1 / float(view.preferredFramesPerSecond ?: 120);

    id<MTLCommandBuffer> commandBuffer = [self.commandQueue commandBuffer];

    // when the menu is hidden the view must not swallow touches meant for the game
    [self.view setUserInteractionEnabled:MenDeal ? YES : NO];

    MTLRenderPassDescriptor* renderPassDescriptor = view.currentRenderPassDescriptor;
    if (renderPassDescriptor != nil)
    {
        id <MTLRenderCommandEncoder> renderEncoder = [commandBuffer renderCommandEncoderWithDescriptor:renderPassDescriptor];
        [renderEncoder pushDebugGroup:@"LavenderUI"];

        ImGui_ImplMetal_NewFrame(renderPassDescriptor);
        ImGui::NewFrame();

        if (MenDeal)
        {
            LavenderPages(&MenDeal);
        }

        ImGui::Render();
        ImDrawData* draw_data = ImGui::GetDrawData();
        ImGui_ImplMetal_RenderDrawData(draw_data, commandBuffer, renderEncoder);

        [renderEncoder popDebugGroup];
        [renderEncoder endEncoding];

        [commandBuffer presentDrawable:view.currentDrawable];
    }

    [commandBuffer commit];
}

- (void)mtkView:(MTKView*)view drawableSizeWillChange:(CGSize)size
{
}

@end
