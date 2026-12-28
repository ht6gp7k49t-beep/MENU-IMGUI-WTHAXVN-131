// ============================================================================
//  LavenderUI.h  -  header-only ImGui skin (indigo + lavender, left icon rail)
//
//  UI ONLY.  No hooks, no game code, no offsets.  Every widget just draws
//  itself and edits the variable YOU pass in (bool* / float* / int*).
//  Wiring those variables to real features is up to you.
//
//  Needs: ImGui 1.82+ (tested on 1.83), C++11.   Include after imgui.h.
// ============================================================================
#pragma once

#if __has_include("IMGUI/imgui.h")
  #include "IMGUI/imgui.h"
#else
  #include "imgui.h"
#endif
#ifdef __OBJC__
  #import <MetalKit/MetalKit.h>
#endif
#include <math.h>
#include <stdio.h>
#include <string.h>
#include <ctype.h>

namespace LUI {

// ----------------------------------------------------------------------------
//  Palette  (sampled from the reference screenshots)
// ----------------------------------------------------------------------------
static const ImU32 kPanel   = IM_COL32( 39,  43,  72, 255);   // window body
static const ImU32 kRail    = IM_COL32( 45,  48,  84, 255);   // left icon rail
static const ImU32 kRow     = IM_COL32( 32,  35,  68, 255);   // dark rows / tracks
static const ImU32 kField   = IM_COL32( 47,  49,  88, 255);   // check boxes, dropdowns
static const ImU32 kLav     = IM_COL32(126, 129, 200, 255);   // main accent
static const ImU32 kLavDim  = IM_COL32( 88,  90, 140, 255);   // secondary tile
static const ImU32 kChip    = IM_COL32(198, 200, 221, 255);   // light arrow chip
static const ImU32 kInk     = IM_COL32( 44,  46,  86, 255);   // dark glyph on light
static const ImU32 kWhite   = IM_COL32(255, 255, 255, 255);
static const ImU32 kTextDim = IM_COL32(164, 168, 206, 255);
static const ImU32 kLine    = IM_COL32(150, 153, 196, 210);   // outlines

// ----------------------------------------------------------------------------
//  Config  (fill once at start-up, everything optional)
// ----------------------------------------------------------------------------
struct Texture {                       // user supplied picture (see LoadTexture below)
    ImTextureID id;
    ImVec2      size;
    Texture() : id(nullptr), size(1, 1) {}
};

typedef void (*IconFn)(ImDrawList*, ImVec2 center, float radius, ImU32 col, ImU32 bg);

struct Config {
    // text
    const char* version  = "VERSION 1.0";
    const char* brand    = "YOUR MENU";          // caption under the right-hand picture
    bool        uppercase = true;                // force A-Z labels (non-ASCII untouched)
    float       scale    = 1.0f;                 // overall size multiplier
    // fonts (all optional, falls back to ImGui::GetFont())
    ImFont*     fontRegular = nullptr;
    ImFont*     fontBold    = nullptr;
    ImFont*     fontItalic  = nullptr;
    ImFont*     fontBoldLarge = nullptr;         // optional bigger bake used for text > 16pt (crisper)
    float       fauxBold    = 0.0f;              // 0 = off.  ~0.03 thickens a single-weight font
    // pictures (all optional, a placeholder is drawn when id == nullptr)
    Texture     hero[8];                         // right-hand picture per tab index
    Texture     banner;                          // home banner character (PNG with alpha looks best)
    Texture     badge;                           // small game icon in the home banner
    Texture     card[4];                         // home category cards
    // rail
    int         tab      = 0;                    // current tab, 0 = home
    int         tabCount = 6;
    IconFn      icons[8] = {nullptr};            // nullptr -> built-in icon
    // home category cards -> which tab they open + caption text
    int         cardTarget[4] = {1, 2, 3, 4};
    const char* cardTitle[4]  = {"CARD 1", "CARD 2", "CARD 3", "CARD 4"};
    const char* cardLine1[4]  = {"FIRST LINE", "FIRST LINE", "FIRST LINE", "FIRST LINE"};
    const char* cardLine2[4]  = {"SECOND LINE", "SECOND LINE", "SECOND LINE", "SECOND LINE"};
};
inline Config& cfg() { static Config c; return c; }

struct HomeInfo {
    const char* greeting = "GOOD EVENING";
    const char* user     = "YOUR NAME";
    const char* badge1   = "YOUR GAME";
    const char* badge2   = "SUBTITLE";
    const char* headline = "YOUR MENU TITLE";
    const char* line1    = "FIRST TAGLINE LINE GOES HERE";
    const char* line2    = "SECOND TAGLINE LINE GOES HERE";
};

// ----------------------------------------------------------------------------
//  small helpers
// ----------------------------------------------------------------------------
inline float   S(float v)                         { return v * cfg().scale; }
inline ImVec2  P(const ImVec2& a, float dx, float dy) { return ImVec2(a.x + dx, a.y + dy); }
inline ImU32   WithA(ImU32 c, int a)              { return (c & 0x00FFFFFFu) | ((ImU32)a << 24); }

inline ImU32 Mix(ImU32 a, ImU32 b, float t) {
    ImVec4 x = ImGui::ColorConvertU32ToFloat4(a), y = ImGui::ColorConvertU32ToFloat4(b);
    return ImGui::ColorConvertFloat4ToU32(ImVec4(x.x + (y.x - x.x) * t, x.y + (y.y - x.y) * t,
                                                 x.z + (y.z - x.z) * t, x.w + (y.w - x.w) * t));
}

// eased 0..1 value kept per widget (state lives in the window's ImGuiStorage)
inline float Anim(ImGuiID id, float target, float speed = 16.0f) {
    ImGuiStorage* st = ImGui::GetStateStorage();
    float v = st->GetFloat(id, target);
    v += (target - v) * (1.0f - expf(-speed * ImGui::GetIO().DeltaTime));
    if (fabsf(target - v) < 0.003f) v = target;
    st->SetFloat(id, v);
    return v;
}

inline ImFont* FReg()  { Config& c = cfg(); return c.fontRegular ? c.fontRegular : ImGui::GetFont(); }
inline ImFont* FBold() { Config& c = cfg(); return c.fontBold ? c.fontBold : ImGui::GetFont(); }
inline ImFont* FItal() { Config& c = cfg(); return c.fontItalic ? c.fontItalic : FBold(); }

struct Str {                                       // optional upper-casing copy
    char b[192];
    explicit Str(const char* s) {
        int i = 0;
        bool up = cfg().uppercase;
        for (; s && s[i] && i < 191; ++i) {
            unsigned char ch = (unsigned char)s[i];
            b[i] = (up && ch < 128) ? (char)toupper(ch) : (char)ch;
        }
        b[i] = 0;
    }
    const char* c() const { return b; }
};

inline ImVec2 TSize(ImFont* f, float px, const char* t) { return f->CalcTextSizeA(px, FLT_MAX, 0.0f, t); }
inline void DrawTxt(ImDrawList* d, ImFont* f, float px, ImVec2 p, ImU32 col, const char* t) {
    Config& c = cfg();
    bool isBold = (f == FBold());
    if (isBold && c.fontBoldLarge && px > S(16)) f = c.fontBoldLarge;
    d->AddText(f, px, p, col, t);
    if (isBold && c.fauxBold > 0.0f) d->AddText(f, px, ImVec2(p.x + px * c.fauxBold, p.y), col, t);
}
inline void Txt(ImDrawList* d, ImFont* f, float px, ImVec2 p, ImU32 col, const char* t) { DrawTxt(d, f, px, p, col, t); }
// italic text: uses cfg().fontItalic if you set one, otherwise shears the bold font
inline void TxtItalic(ImDrawList* d, float px, ImVec2 p, ImU32 col, const char* t) {
    Config& c = cfg();
    if (c.fontItalic) { DrawTxt(d, c.fontItalic, px, p, col, t); return; }
    int v0 = d->VtxBuffer.Size;
    DrawTxt(d, FBold(), px, p, col, t);
    float baseY = p.y + px * 0.85f;
    for (int i = v0; i < d->VtxBuffer.Size; ++i) {
        ImDrawVert& v = d->VtxBuffer.Data[i];
        v.pos.x += (baseY - v.pos.y) * 0.20f;
    }
}
// centred inside [a,b]
inline void TxtC(ImDrawList* d, ImFont* f, float px, ImVec2 a, ImVec2 b, ImU32 col, const char* t) {
    ImVec2 s = TSize(f, px, t);
    DrawTxt(d, f, px, ImVec2(a.x + ((b.x - a.x) - s.x) * 0.5f, a.y + ((b.y - a.y) - s.y) * 0.5f), col, t);
}
// left aligned, vertically centred inside [a,b]
inline void TxtL(ImDrawList* d, ImFont* f, float px, ImVec2 a, ImVec2 b, float padX, ImU32 col, const char* t) {
    ImVec2 s = TSize(f, px, t);
    DrawTxt(d, f, px, ImVec2(a.x + padX, a.y + ((b.y - a.y) - s.y) * 0.5f), col, t);
}
inline void TxtR(ImDrawList* d, ImFont* f, float px, ImVec2 a, ImVec2 b, float padX, ImU32 col, const char* t) {
    ImVec2 s = TSize(f, px, t);
    DrawTxt(d, f, px, ImVec2(b.x - padX - s.x, a.y + ((b.y - a.y) - s.y) * 0.5f), col, t);
}

inline void SoftShadow(ImDrawList* d, ImVec2 a, ImVec2 b, float r, int alpha, float spread) {
    for (int i = 3; i >= 1; --i) {
        float e = spread * i / 3.0f;
        d->AddRectFilled(ImVec2(a.x - e, a.y - e + spread * 0.5f), ImVec2(b.x + e, b.y + e + spread * 0.5f),
                         IM_COL32(0, 0, 0, alpha / (i + 1)), r + e);
    }
}

// ----------------------------------------------------------------------------
//  vector icons  (swap for your icon font by setting cfg().icons[i])
// ----------------------------------------------------------------------------
inline void IcoHome(ImDrawList* d, ImVec2 c, float r, ImU32 col, ImU32 bg) {
    d->AddTriangleFilled(P(c, 0, -r), P(c, -r * 1.08f, -r * 0.02f), P(c, r * 1.08f, -r * 0.02f), col);
    d->AddRectFilled(P(c, -r * 0.8f, -r * 0.18f), P(c, r * 0.8f, r * 0.92f), col, r * 0.22f);
    d->AddRectFilled(P(c, -r * 0.34f, r * 0.42f), P(c, r * 0.34f, r * 0.62f), bg, r * 0.1f);
}
inline void IcoTurbine(ImDrawList* d, ImVec2 c, float r, ImU32 col, ImU32 bg) {
    d->AddCircle(c, r, col, 40, r * 0.17f);
    for (int i = 0; i < 6; ++i) {
        float a = i * 1.0471976f;
        d->AddLine(P(c, cosf(a) * r * 0.22f, sinf(a) * r * 0.22f),
                   P(c, cosf(a + 0.95f) * r * 0.80f, sinf(a + 0.95f) * r * 0.80f), col, r * 0.20f);
    }
    d->AddCircleFilled(c, r * 0.16f, col, 16);
}
inline void IcoLayers(ImDrawList* d, ImVec2 c, float r, ImU32 col, ImU32 bg) {
    ImVec2 top[4] = { P(c, 0, -r * 0.98f), P(c, r * 1.08f, -r * 0.46f), P(c, 0, r * 0.06f), P(c, -r * 1.08f, -r * 0.46f) };
    d->AddConvexPolyFilled(top, 4, col);
    ImVec2 m[3] = { P(c, -r * 1.08f, r * 0.14f), P(c, 0, r * 0.66f), P(c, r * 1.08f, r * 0.14f) };
    d->AddPolyline(m, 3, col, 0, r * 0.27f);
    ImVec2 b[3] = { P(c, -r * 1.08f, r * 0.64f), P(c, 0, r * 1.16f), P(c, r * 1.08f, r * 0.64f) };
    d->AddPolyline(b, 3, col, 0, r * 0.27f);
}
inline void IcoPie(ImDrawList* d, ImVec2 c, float r, ImU32 col, ImU32 bg) {
    d->AddCircleFilled(c, r, col, 40);
    d->PathLineTo(c); d->PathArcTo(c, r * 1.04f, -1.75f, -0.35f, 14); d->PathFillConvex(bg);
    d->PathLineTo(c); d->PathArcTo(c, r * 1.04f, 1.40f, 2.80f, 14);  d->PathFillConvex(bg);
}
inline void IcoIris(ImDrawList* d, ImVec2 c, float r, ImU32 col, ImU32 bg) {
    d->AddCircle(c, r, col, 40, r * 0.17f);
    for (int i = 0; i < 6; ++i) {
        float a = i * 1.0471976f + 0.3f;
        d->AddLine(P(c, cosf(a) * r * 0.97f, sinf(a) * r * 0.97f),
                   P(c, cosf(a + 2.0f) * r * 0.42f, sinf(a + 2.0f) * r * 0.42f), col, r * 0.17f);
    }
}
inline void IcoBell(ImDrawList* d, ImVec2 c, float r, ImU32 col, ImU32 bg) {
    d->AddCircle(c, r, col, 40, r * 0.17f);
    d->AddCircleFilled(P(c, 0, -r * 0.12f), r * 0.40f, col, 24);
    d->AddRectFilled(P(c, -r * 0.40f, -r * 0.12f), P(c, r * 0.40f, r * 0.26f), col);
    d->AddRectFilled(P(c, -r * 0.56f, r * 0.20f), P(c, r * 0.56f, r * 0.36f), col, r * 0.08f);
    d->AddCircleFilled(P(c, 0, r * 0.52f), r * 0.12f, col, 12);
}
inline void IcoExit(ImDrawList* d, ImVec2 c, float r, ImU32 col, ImU32 bg) {
    ImVec2 br[4] = { P(c, r * 0.15f, -r * 0.9f), P(c, -r * 0.9f, -r * 0.9f), P(c, -r * 0.9f, r * 0.9f), P(c, r * 0.15f, r * 0.9f) };
    d->AddPolyline(br, 4, col, 0, r * 0.21f);
    d->AddLine(P(c, -r * 0.3f, 0), P(c, r * 0.95f, 0), col, r * 0.21f);
    ImVec2 ah[3] = { P(c, r * 0.4f, -r * 0.52f), P(c, r * 0.95f, 0), P(c, r * 0.4f, r * 0.52f) };
    d->AddPolyline(ah, 3, col, 0, r * 0.21f);
}
inline void IcoArrowDR(ImDrawList* d, ImVec2 c, float r, ImU32 col, ImU32 bg) {
    float t = r * 0.30f;
    d->AddLine(P(c, -r * 0.55f, -r * 0.55f), P(c, r * 0.55f, r * 0.55f), col, t);
    d->AddLine(P(c, r * 0.55f, r * 0.55f), P(c, r * 0.55f, -r * 0.12f), col, t);
    d->AddLine(P(c, r * 0.55f, r * 0.55f), P(c, -r * 0.12f, r * 0.55f), col, t);
}
inline void IcoCheck(ImDrawList* d, ImVec2 c, float r, ImU32 col, ImU32 bg) {
    ImVec2 p[3] = { P(c, -r * 0.55f, r * 0.02f), P(c, -r * 0.14f, r * 0.46f), P(c, r * 0.62f, -r * 0.42f) };
    d->AddPolyline(p, 3, col, 0, r * 0.30f);
}
inline void IcoBackHome(ImDrawList* d, ImVec2 c, float r, ImU32 col, ImU32 bg) {
    d->AddRectFilled(P(c, -r * 0.95f, -r * 0.3f), P(c, r * 0.95f, r * 0.95f), col, r * 0.28f);
    d->AddRectFilled(P(c, -r * 0.4f, r * 0.48f), P(c, r * 0.4f, r * 0.68f), bg, r * 0.1f);
    ImVec2 a[3] = { P(c, -r * 0.25f, -r * 0.78f), P(c, -r * 0.72f, -r * 0.42f), P(c, -r * 0.25f, -r * 0.06f) };
    d->AddPolyline(a, 3, col, 0, r * 0.24f);
    ImVec2 t[3] = { P(c, -r * 0.62f, -r * 0.42f), P(c, r * 0.35f, -r * 0.42f), P(c, r * 0.62f, -r * 0.62f) };
    d->AddPolyline(t, 3, col, 0, r * 0.24f);
}

inline IconFn DefaultIcon(int i) {
    static IconFn defs[6] = { IcoHome, IcoTurbine, IcoLayers, IcoPie, IcoIris, IcoBell };
    return defs[i < 0 ? 0 : (i > 5 ? 5 : i)];
}

// ----------------------------------------------------------------------------
//  pictures
// ----------------------------------------------------------------------------
// "cover" fit + rounded corners. Draws a placeholder if no texture is set.
inline void DrawArt(ImDrawList* d, const Texture& t, ImVec2 a, ImVec2 b, float r,
                    ImDrawFlags flags = ImDrawFlags_RoundCornersAll, float focusY = 0.18f, bool label = false) {
    if (t.id) {
        float w = b.x - a.x, h = b.y - a.y;
        float ta = t.size.x / t.size.y, ra = w / h;
        ImVec2 uv0(0, 0), uv1(1, 1);
        if (ta > ra) { float k = ra / ta; uv0.x = (1 - k) * 0.5f; uv1.x = uv0.x + k; }
        else         { float k = ta / ra; uv0.y = (1 - k) * focusY; uv1.y = uv0.y + k; }
        d->AddImageRounded(t.id, a, b, uv0, uv1, IM_COL32_WHITE, r, flags);
        return;
    }
    d->AddRectFilled(a, b, IM_COL32(58, 62, 116, 255), r, flags);
    float w = b.x - a.x, h = b.y - a.y;
    ImVec2 c(a.x + w * 0.5f, a.y + h * 0.40f);
    d->PushClipRect(a, b, true);
    d->AddCircleFilled(c, fminf(w, h) * 0.15f, IM_COL32(86, 90, 152, 255), 32);
    d->AddRectFilled(P(c, -w * 0.28f, h * 0.20f), P(c, w * 0.28f, h * 0.80f), IM_COL32(86, 90, 152, 255), w * 0.16f);
    d->PopClipRect();
    if (label) {
        Str s("YOUR IMAGE");
        TxtC(d, FBold(), S(8.5f), P(a, 0, h * 0.04f), P(b, 0, -h * 0.84f), IM_COL32(150, 154, 210, 200), s.c());
    }
}

// ----------------------------------------------------------------------------
//  window frame
// ----------------------------------------------------------------------------
struct Lay { ImVec2 o, sz; float rightX, rightW, contentX, contentW; };
inline Lay L() {
    Lay l;
    l.o = ImGui::GetWindowPos();
    l.sz = ImGui::GetWindowSize();
    l.rightW = S(196);
    l.rightX = l.sz.x - S(12) - l.rightW;
    l.contentX = S(86);
    l.contentW = l.rightX - l.contentX - S(10);
    return l;
}

struct FrameState { int vars; int cols; };
inline FrameState& FS() { static FrameState f = {0, 0}; return f; }

inline void DrawRailAndHeader(bool* open) {
    Config& c = cfg();
    Lay l = L();
    ImDrawList* d = ImGui::GetWindowDrawList();

    // body
    d->AddRectFilled(l.o, P(l.o, l.sz.x, l.sz.y), kPanel, S(26));
    d->AddRect(l.o, P(l.o, l.sz.x, l.sz.y), IM_COL32(255, 255, 255, 28), S(26), 0, S(1.2f));

    // rail
    d->AddRectFilled(P(l.o, S(12), S(12)), P(l.o, S(72), l.sz.y - S(12)), kRail, S(30));
    for (int i = 0; i < c.tabCount; ++i) {
        ImVec2 ctr = P(l.o, S(42), S(52) + i * S(48));
        ImGui::SetCursorScreenPos(P(ctr, -S(24), -S(22)));
        char idb[16]; snprintf(idb, sizeof(idb), "##rail%d", i);
        if (ImGui::InvisibleButton(idb, ImVec2(S(48), S(44)))) c.tab = i;
        float t = Anim(ImGui::GetID(idb) + 3, c.tab == i ? 1.0f : 0.0f, 18.0f);
        if (t > 0.01f) d->AddCircleFilled(ctr, S(21), WithA(kLav, (int)(40 * t)), 32);
        ImU32 col = Mix(IM_COL32(108, 112, 156, 255), kWhite, t);
        IconFn fn = c.icons[i] ? c.icons[i] : DefaultIcon(i);
        fn(d, ctr, S(10.5f) + S(1.0f) * t, col, kRail);
    }

    // header (version pill + exit)
    ImVec2 va = P(l.o, l.rightX, S(14)), vb = P(l.o, l.rightX + S(154), S(44));
    d->AddRect(va, vb, kLine, S(11), 0, S(1.4f));
    Str ver(c.version);
    TxtC(d, FBold(), S(11.5f), va, vb, kWhite, ver.c());

    ImVec2 ea = P(l.o, l.rightX + S(162), S(12)), eb = P(l.o, l.rightX + S(196), S(46));
    ImGui::SetCursorScreenPos(ea);
    if (ImGui::InvisibleButton("##lui_exit", ImVec2(eb.x - ea.x, eb.y - ea.y)) && open) *open = false;
    float eh = Anim(ImGui::GetID("##lui_exit") + 5, ImGui::IsItemActive() ? 1.0f : 0.0f, 24.0f);
    d->AddRectFilled(ea, eb, WithA(kLav, (int)(70 * eh)), S(11));
    d->AddRect(ea, eb, kLine, S(11), 0, S(1.4f));
    IcoExit(d, P(ea, (eb.x - ea.x) * 0.5f, (eb.y - ea.y) * 0.5f), S(9), kWhite, kPanel);
}

// Window begin/end.  Call End() every time, even if Begin() returned false.
inline bool Begin(bool* open, ImVec2 size = ImVec2(660, 340)) {
    ImGuiIO& io = ImGui::GetIO();
    ImVec2 sz(S(size.x), S(size.y));
    ImGui::SetNextWindowSize(sz, ImGuiCond_Always);
    ImGui::SetNextWindowPos(ImVec2((io.DisplaySize.x - sz.x) * 0.5f, (io.DisplaySize.y - sz.y) * 0.5f), ImGuiCond_FirstUseEver);

    FS().vars = 0; FS().cols = 0;
    ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(0, 0));          FS().vars++;
    ImGui::PushStyleVar(ImGuiStyleVar_WindowBorderSize, 0.0f);               FS().vars++;
    ImGui::PushStyleVar(ImGuiStyleVar_WindowRounding, S(26));                FS().vars++;
    ImGui::PushStyleVar(ImGuiStyleVar_ItemSpacing, ImVec2(S(8), S(8)));      FS().vars++;
    ImGui::PushStyleVar(ImGuiStyleVar_ScrollbarSize, S(5));                  FS().vars++;
    ImGui::PushStyleVar(ImGuiStyleVar_ScrollbarRounding, S(5));              FS().vars++;
    ImGui::PushStyleColor(ImGuiCol_WindowBg, ImVec4(0, 0, 0, 0));            FS().cols++;
    ImGui::PushStyleColor(ImGuiCol_ScrollbarBg, ImVec4(0, 0, 0, 0));         FS().cols++;
    ImGui::PushStyleColor(ImGuiCol_ScrollbarGrab, ImGui::ColorConvertU32ToFloat4(WithA(kLav, 120))); FS().cols++;
    ImGui::PushStyleColor(ImGuiCol_ScrollbarGrabHovered, ImGui::ColorConvertU32ToFloat4(WithA(kLav, 180))); FS().cols++;
    ImGui::PushStyleColor(ImGuiCol_ScrollbarGrabActive, ImGui::ColorConvertU32ToFloat4(kLav)); FS().cols++;

    bool vis = ImGui::Begin("##lavender_ui", nullptr,
        ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoScrollbar |
        ImGuiWindowFlags_NoScrollWithMouse | ImGuiWindowFlags_NoCollapse | ImGuiWindowFlags_NoSavedSettings);
    if (vis) DrawRailAndHeader(open);
    return vis;
}
inline void End() {
    ImGui::End();
    ImGui::PopStyleColor(FS().cols);
    ImGui::PopStyleVar(FS().vars);
}

// ----------------------------------------------------------------------------
//  pages
// ----------------------------------------------------------------------------
inline void HeroPanel(int idx) {
    Config& c = cfg();
    Lay l = L();
    ImDrawList* d = ImGui::GetWindowDrawList();
    ImVec2 a = P(l.o, l.rightX, S(54)), b = P(l.o, l.rightX + l.rightW, l.sz.y - S(34));
    DrawArt(d, c.hero[idx < 0 ? 0 : (idx > 7 ? 7 : idx)], a, b, S(24), ImDrawFlags_RoundCornersAll, 0.18f, true);
    d->AddRect(a, b, IM_COL32(255, 255, 255, 150), S(24), 0, S(1.6f));

    float bh = S(42);
    ImVec2 ba = P(b, -(b.x - a.x) + S(10), -S(10) - bh), bb = P(b, -S(10), -S(10));
    ImGui::SetCursorScreenPos(ba);
    if (ImGui::InvisibleButton("##lui_back", ImVec2(bb.x - ba.x, bh))) c.tab = 0;
    float pr = Anim(ImGui::GetID("##lui_back") + 9, ImGui::IsItemActive() ? 1.0f : 0.0f, 24.0f);
    ImU32 fill = Mix(kLav, IM_COL32(100, 103, 172, 255), pr);
    SoftShadow(d, ba, bb, S(21), 90, S(6));
    d->AddRectFilled(ba, bb, fill, S(21));
    IcoBackHome(d, P(ba, S(30), bh * 0.5f), S(13), kWhite, fill);
    d->AddLine(P(ba, S(58), S(9)), P(ba, S(58), bh - S(9)), WithA(kWhite, 210), S(1.5f));
    Str s1("BACK"), s2("HOME");
    Txt(d, FBold(), S(9.5f), P(ba, S(70), S(5)), kWhite, s1.c());
    Txt(d, FBold(), S(17), P(ba, S(70), S(14)), kWhite, s2.c());

    Str br(c.brand);
    TxtC(d, FBold(), S(10.5f), P(l.o, l.rightX, l.sz.y - S(32)), P(l.o, l.rightX + l.rightW, l.sz.y - S(12)), kWhite, br.c());
}

inline bool BeginContent(const char* id, float x, float y) {
    Lay l = L();
    ImGui::SetCursorScreenPos(P(l.o, x, y));
    ImGui::PushStyleColor(ImGuiCol_ChildBg, ImVec4(0, 0, 0, 0));
    ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(0, 0));
    return ImGui::BeginChild(id, ImVec2(l.contentW, l.sz.y - y - S(12)), false, ImGuiWindowFlags_NoBackground);
}
inline void EndContent() {
    ImGui::EndChild();
    ImGui::PopStyleVar();
    ImGui::PopStyleColor();
}

// A normal page: title on the left, picture + BACK HOME on the right.
// Always call EndPage() afterwards.  heroIdx picks cfg().hero[heroIdx].
inline bool Page(const char* title, int heroIdx = 1) {
    Lay l = L();
    ImDrawList* d = ImGui::GetWindowDrawList();
    Str t(title);
    Txt(d, FBold(), S(15.5f), P(l.o, l.contentX, S(17)), kWhite, t.c());
    HeroPanel(heroIdx);
    return BeginContent("##lui_page", l.contentX, S(46));
}
inline void EndPage() { EndContent(); }

// Home page: greeting + banner + 4 category cards.  Returns clicked card (-1 none).
// Put your own widgets after it, then call HomeEnd().
inline int HomeBegin(const HomeInfo& h) {
    Config& c = cfg();
    Lay l = L();
    ImDrawList* d = ImGui::GetWindowDrawList();

    // greeting
    Str g(h.greeting), u(h.user);
    Txt(d, FBold(), S(13), P(l.o, l.contentX, S(19)), kLav, g.c());
    float gw = TSize(FBold(), S(13), g.c()).x;
    Txt(d, FBold(), S(13), P(l.o, l.contentX + gw + S(10), S(19)), kWhite, u.c());

    // banner
    float by = S(46), bh = S(120);
    ImVec2 ba = P(l.o, l.contentX, by), bb = P(l.o, l.contentX + l.contentW, by + bh);
    d->AddRectFilled(ba, bb, IM_COL32(45, 49, 88, 255), S(22));
    d->AddRect(ba, bb, IM_COL32(255, 255, 255, 46), S(22), 0, S(1.2f));
    d->AddRect(P(ba, S(6), S(6)), P(bb, -S(6), -S(6)), IM_COL32(255, 255, 255, 18), S(17), 0, S(1.0f));

    // banner art (right side, may poke out of the top)
    ImVec2 aa = P(ba, l.contentW * 0.46f, -S(28)), ab = P(bb, -S(2), -S(2));
    if (c.banner.id) {
        float hh = ab.y - aa.y, ww = hh * (c.banner.size.x / c.banner.size.y);
        d->AddImage(c.banner.id, ImVec2(ab.x - ww, aa.y), ab, ImVec2(0, 0), ImVec2(1, 1));
    } else {
        ImVec2 cc((aa.x + ab.x) * 0.5f, aa.y + (ab.y - aa.y) * 0.42f);
        d->AddCircleFilled(cc, S(22), IM_COL32(70, 74, 132, 255), 32);
        d->PushClipRect(P(aa, 0, 0), P(ab, 0, 0), true);
        d->AddRectFilled(P(cc, -S(40), S(24)), P(cc, S(40), S(120)), IM_COL32(70, 74, 132, 255), S(26));
        d->PopClipRect();
    }

    // badge
    ImVec2 pa = P(ba, S(12), S(12)), pb = P(ba, S(12) + S(172), S(12) + S(36));
    d->AddRectFilled(pa, pb, kLav, S(18));
    ImVec2 ia = P(pa, S(3), S(3)), ib = P(pa, S(33), S(33));
    DrawArt(d, c.badge, ia, ib, S(8));
    Str b1(h.badge1), b2(h.badge2);
    Txt(d, FBold(), S(7.5f), P(pa, S(42), S(6)), WithA(kWhite, 210), b1.c());
    Txt(d, FBold(), S(10.5f), P(pa, S(42), S(17)), kWhite, b2.c());

    Str hl(h.headline), l1(h.line1), l2(h.line2);
    Txt(d, FBold(), S(23), P(ba, S(14), S(54)), kWhite, hl.c());
    Txt(d, FBold(), S(8), P(ba, S(14), S(86)), WithA(kWhite, 235), l1.c());
    Txt(d, FBold(), S(8), P(ba, S(14), S(98)), WithA(kWhite, 235), l2.c());

    // 2x2 cards
    int clicked = -1;
    float cw = (l.rightW - S(8)) * 0.5f, ch = (l.sz.y - S(12) - S(54) - S(8)) * 0.5f;
    for (int i = 0; i < 4; ++i) {
        ImVec2 a = P(l.o, l.rightX + (i % 2) * (cw + S(8)), S(54) + (i / 2) * (ch + S(8)));
        ImVec2 b = P(a, cw, ch);
        ImGui::SetCursorScreenPos(a);
        char idb[16]; snprintf(idb, sizeof(idb), "##card%d", i);
        if (ImGui::InvisibleButton(idb, ImVec2(cw, ch))) { clicked = i; c.tab = c.cardTarget[i]; }
        float pr = Anim(ImGui::GetID(idb) + 11, ImGui::IsItemActive() ? 1.0f : 0.0f, 24.0f);
        DrawArt(d, c.card[i], a, b, S(18));
        d->AddRectFilled(P(b, -cw, -S(64)), b, IM_COL32(18, 20, 46, 120), S(18), ImDrawFlags_RoundCornersBottom);
        d->AddRectFilled(P(b, -cw, -S(40)), b, IM_COL32(18, 20, 46, 110), S(18), ImDrawFlags_RoundCornersBottom);
        if (pr > 0.01f) d->AddRectFilled(a, b, IM_COL32(20, 22, 50, (int)(90 * pr)), S(18));
        d->AddRect(a, b, IM_COL32(255, 255, 255, 120), S(18), 0, S(1.3f));
        Str ct(c.cardTitle[i]), cl1(c.cardLine1[i]), cl2(c.cardLine2[i]);
        Txt(d, FBold(), S(14), P(b, -cw + S(9), -S(50)), kWhite, ct.c());
        d->AddRectFilled(P(b, -cw + S(9), -S(28)), P(b, -cw + S(11), -S(10)), kLav, S(1));
        Txt(d, FBold(), S(7.2f), P(b, -cw + S(16), -S(28)), kWhite, cl1.c());
        Txt(d, FBold(), S(7.2f), P(b, -cw + S(16), -S(18)), kWhite, cl2.c());
    }

    BeginContent("##lui_home", l.contentX, by + bh + S(10));
    return clicked;
}
inline void HomeEnd() { EndContent(); }

// ----------------------------------------------------------------------------
//  widgets      (w = 0  ->  use all remaining width of the row)
// ----------------------------------------------------------------------------
inline float ColW(int n) {                       // width of one of n columns, call at start of a row
    return (ImGui::GetContentRegionAvail().x - S(8) * (n - 1)) / n;
}
inline void SameLine() { ImGui::SameLine(0, S(8)); }

// small bold caption line  ("MOD SKILL BUTTONS | EFFECTS")
inline void Caption(const char* text) {
    ImDrawList* d = ImGui::GetWindowDrawList();
    ImVec2 p = ImGui::GetCursorScreenPos();
    Str s(text);
    Txt(d, FBold(), S(10.5f), P(p, S(2), 0), kWhite, s.c());
    ImGui::Dummy(ImVec2(1, S(13)));
}

// big lavender tile with title + italic sub line + arrow chip
inline bool ActionTile(const char* title, const char* sub, bool primary = true, float w = 0, float h = 0) {
    ImDrawList* d = ImGui::GetWindowDrawList();
    if (w <= 0) w = ImGui::GetContentRegionAvail().x;
    if (h <= 0) h = S(54);
    ImVec2 a = ImGui::GetCursorScreenPos();
    bool clicked = ImGui::InvisibleButton(title, ImVec2(w, h));
    ImGuiID id = ImGui::GetID(title);
    float pr = Anim(id + 7, ImGui::IsItemActive() ? 1.0f : 0.0f, 24.0f);
    float sh = pr * S(1.5f);
    a = P(a, sh, sh); ImVec2 b = P(a, w - sh * 2, h - sh * 2);
    ImU32 base = primary ? kLav : kLavDim;
    d->AddRectFilled(a, b, Mix(base, IM_COL32(60, 62, 120, 255), pr * 0.35f), S(20));

    Str t(title), s(sub ? sub : "");
    float th = S(15), sh2 = S(9);
    bool hasSub = sub && sub[0];
    float total = th + (hasSub ? sh2 + S(1) : 0);
    float y = a.y + ((b.y - a.y) - total) * 0.5f - S(1);
    Txt(d, FBold(), th, ImVec2(a.x + S(16), y), primary ? kWhite : IM_COL32(215, 217, 244, 255), t.c());
    if (hasSub) TxtItalic(d, sh2, ImVec2(a.x + S(16), y + th + S(1)), primary ? IM_COL32(222, 224, 252, 255) : IM_COL32(172, 176, 216, 255), s.c());

    float cs = S(28);
    ImVec2 ca = ImVec2(b.x - S(12) - cs, a.y + ((b.y - a.y) - cs) * 0.5f), cb = P(ca, cs, cs);
    ImU32 chip = primary ? kChip : IM_COL32(150, 153, 190, 255);
    d->AddRectFilled(ca, cb, chip, S(9));
    IcoArrowDR(d, P(ca, cs * 0.5f, cs * 0.5f), S(7.5f), kInk, chip);
    return clicked;
}

// square check box + label + small grey sub text
inline bool Check(const char* label, const char* sub, bool* v, float w = 0) {
    ImDrawList* d = ImGui::GetWindowDrawList();
    if (w <= 0) w = ImGui::GetContentRegionAvail().x;
    float h = S(38);
    ImVec2 a = ImGui::GetCursorScreenPos();
    bool clicked = ImGui::InvisibleButton(label, ImVec2(w, h));
    if (clicked) *v = !*v;
    ImGuiID id = ImGui::GetID(label);
    float t = Anim(id + 1, *v ? 1.0f : 0.0f, 18.0f);

    float bs = S(32);
    ImVec2 ba = P(a, 0, (h - bs) * 0.5f), bb = P(ba, bs, bs);
    d->AddRectFilled(ba, bb, Mix(kField, IM_COL32(64, 67, 118, 255), t), S(10));
    if (t > 0.02f) {
        d->AddRect(ba, bb, WithA(kLav, (int)(200 * t)), S(10), 0, S(1.6f));
        IcoCheck(d, P(ba, bs * 0.5f, bs * 0.5f), S(8.5f) * (0.7f + 0.3f * t), WithA(kWhite, (int)(255 * t)), kField);
    }
    Str s(label), u(sub ? sub : "");
    bool hasSub = sub && sub[0];
    float tx = a.x + bs + S(10);
    if (hasSub) {
        Txt(d, FBold(), S(11.5f), ImVec2(tx, a.y + S(5)), kWhite, s.c());
        Txt(d, FBold(), S(7.5f), ImVec2(tx, a.y + S(21)), WithA(kWhite, 215), u.c());
    } else {
        TxtL(d, FBold(), S(11.5f), ImVec2(tx - S(0), a.y), ImVec2(a.x + w, a.y + h), 0, kWhite, s.c());
    }
    return clicked;
}

// wide pill toggle, text changes colour when on
inline bool BigToggle(const char* label, bool* v, float w = 0) {
    ImDrawList* d = ImGui::GetWindowDrawList();
    if (w <= 0) w = ImGui::GetContentRegionAvail().x;
    float h = S(38);
    ImVec2 a = ImGui::GetCursorScreenPos(), b = P(a, w, h);
    bool clicked = ImGui::InvisibleButton(label, ImVec2(w, h));
    if (clicked) *v = !*v;
    float t = Anim(ImGui::GetID(label) + 1, *v ? 1.0f : 0.0f, 16.0f);
    d->AddRectFilled(a, b, Mix(kRow, kLav, t), h * 0.5f);
    d->AddRect(a, b, WithA(kLav, (int)(150 * (1 - t))), h * 0.5f, 0, S(1.3f));
    Str s(label);
    ImU32 tc = Mix(kLav, kWhite, t);
    float tw = TSize(FBold(), S(12.5f), s.c()).x;
    float ix = t > 0.01f ? S(11) * t : 0.0f;
    TxtC(d, FBold(), S(12.5f), P(a, ix, 0), b, tc, s.c());
    if (t > 0.05f) IcoCheck(d, ImVec2(a.x + w * 0.5f - tw * 0.5f - S(8), a.y + h * 0.5f), S(7), WithA(kWhite, (int)(255 * t)), kLav);
    return clicked;
}

// outlined pill with a round knob that slides   ("STAR COUNT 179")
inline bool Switch(const char* label, bool* v, float w = 0) {
    ImDrawList* d = ImGui::GetWindowDrawList();
    if (w <= 0) w = ImGui::GetContentRegionAvail().x;
    float h = S(38);
    ImVec2 a = ImGui::GetCursorScreenPos(), b = P(a, w, h);
    bool clicked = ImGui::InvisibleButton(label, ImVec2(w, h));
    if (clicked) *v = !*v;
    float t = Anim(ImGui::GetID(label) + 1, *v ? 1.0f : 0.0f, 16.0f);
    d->AddRectFilled(a, b, Mix(kRow, IM_COL32(86, 88, 160, 255), t), h * 0.5f);
    d->AddRect(a, b, Mix(WithA(kLav, 170), kLav, t), h * 0.5f, 0, S(1.6f));
    float kr = (h - S(10)) * 0.5f;
    float kx = a.x + S(5) + kr + t * (w - S(10) - kr * 2);
    d->AddCircleFilled(ImVec2(kx, a.y + h * 0.5f + S(1)), kr, IM_COL32(0, 0, 0, 50), 24);
    d->AddCircleFilled(ImVec2(kx, a.y + h * 0.5f), kr, kWhite, 24);
    Str s(label);
    float inset = kr * 2 + S(10);
    TxtC(d, FBold(), S(11.5f), P(a, t > 0.5f ? 0 : inset, 0), P(b, t > 0.5f ? -inset : 0, 0), kWhite, s.c());
    return clicked;
}

// big lavender switch with a white sliding pill  ("OFF HACK  <<")
inline bool BigSwitch(const char* textOn, const char* textOff, bool* v, float w = 0) {
    ImDrawList* d = ImGui::GetWindowDrawList();
    if (w <= 0) w = ImGui::GetContentRegionAvail().x;
    float h = S(44);
    ImVec2 a = ImGui::GetCursorScreenPos(), b = P(a, w, h);
    bool clicked = ImGui::InvisibleButton(textOff, ImVec2(w, h));
    if (clicked) *v = !*v;
    float t = Anim(ImGui::GetID(textOff) + 1, *v ? 1.0f : 0.0f, 14.0f);
    d->AddRectFilled(a, b, Mix(kLav, IM_COL32(112, 116, 196, 255), t), h * 0.5f);
    float kw = S(74), kh = h - S(10);
    float kx = a.x + w - S(5) - kw - t * (w - S(10) - kw);
    ImVec2 ka(kx, a.y + S(5)), kb(kx + kw, a.y + S(5) + kh);
    d->AddRectFilled(P(ka, 0, S(1.5f)), P(kb, 0, S(1.5f)), IM_COL32(0, 0, 0, 45), kh * 0.5f);
    d->AddRectFilled(ka, kb, kWhite, kh * 0.5f);
    ImVec2 gc((ka.x + kb.x) * 0.5f, (ka.y + kb.y) * 0.5f);
    float dir = t > 0.5f ? 1.0f : -1.0f;                         // « or »
    for (int i = 0; i < 2; ++i) {
        float ox = (i - 0.5f) * S(9);
        ImVec2 p[3] = { ImVec2(gc.x + ox - dir * S(3.5f), gc.y - S(6)), ImVec2(gc.x + ox + dir * S(3.5f), gc.y), ImVec2(gc.x + ox - dir * S(3.5f), gc.y + S(6)) };
        d->AddPolyline(p, 3, kInk, 0, S(3.0f));
    }
    Str s(*v ? textOn : textOff);
    float lx0 = a.x, lx1 = ka.x;
    if (t > 0.5f) { lx0 = kb.x; lx1 = b.x; }
    TxtC(d, FBold(), S(17), ImVec2(lx0, a.y), ImVec2(lx1, b.y), kWhite, s.c());
    return clicked;
}

// picture button (banner style)
inline bool ImageButton(const char* label, const Texture& tex, float w = 0, float h = 0) {
    ImDrawList* d = ImGui::GetWindowDrawList();
    if (w <= 0) w = ImGui::GetContentRegionAvail().x;
    if (h <= 0) h = S(44);
    ImVec2 a = ImGui::GetCursorScreenPos(), b = P(a, w, h);
    bool clicked = ImGui::InvisibleButton(label, ImVec2(w, h));
    float pr = Anim(ImGui::GetID(label) + 7, ImGui::IsItemActive() ? 1.0f : 0.0f, 24.0f);
    DrawArt(d, tex, a, b, S(14), ImDrawFlags_RoundCornersAll, 0.5f);
    d->AddRectFilled(a, b, IM_COL32(20, 22, 50, (int)(60 + 60 * pr)), S(14));
    d->AddRect(a, b, kLine, S(14), 0, S(1.6f));
    Str s(label);
    TxtC(d, FBold(), S(14), P(a, S(1), S(1)), P(b, S(1), S(1)), IM_COL32(0, 0, 0, 130), s.c());
    TxtC(d, FBold(), S(14), a, b, kWhite, s.c());
    return clicked;
}

// drop-down list.  caption may be nullptr.
inline bool Dropdown(const char* caption, const char* id, int* cur, const char* const* items, int count, float w = 0) {
    ImDrawList* d = ImGui::GetWindowDrawList();
    if (w <= 0) w = ImGui::GetContentRegionAvail().x;
    if (caption && caption[0]) Caption(caption);
    ImGui::PushID(id);                                   // unique popup id per dropdown
    float h = S(36);
    ImVec2 a = ImGui::GetCursorScreenPos(), b = P(a, w, h);
    bool opened = ImGui::InvisibleButton("##btn", ImVec2(w, h));
    ImGuiID pid = ImGui::GetID("##btn");
    if (opened) ImGui::OpenPopup("##lui_dd");
    float pr = Anim(pid + 7, ImGui::IsItemActive() ? 1.0f : 0.0f, 24.0f);
    d->AddRectFilled(a, b, Mix(kField, IM_COL32(60, 63, 112, 255), pr), S(14));
    Str s(items[*cur]);
    TxtL(d, FBold(), S(11.5f), a, b, S(14), kWhite, s.c());
    ImVec2 tc(b.x - S(20), a.y + h * 0.5f);
    d->AddTriangleFilled(P(tc, -S(6), -S(3.5f)), P(tc, S(6), -S(3.5f)), P(tc, 0, S(4.5f)), kWhite);

    bool changed = false;
    ImGui::SetNextWindowPos(P(a, 0, h + S(4)));
    ImGui::SetNextWindowSize(ImVec2(w, 0));
    ImGui::PushStyleVar(ImGuiStyleVar_WindowRounding, S(14));
    ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(S(6), S(6)));
    ImGui::PushStyleVar(ImGuiStyleVar_ItemSpacing, ImVec2(0, S(2)));
    ImGui::PushStyleVar(ImGuiStyleVar_PopupBorderSize, 0.0f);
    ImGui::PushStyleColor(ImGuiCol_PopupBg, ImGui::ColorConvertU32ToFloat4(IM_COL32(35, 37, 74, 252)));
    if (ImGui::BeginPopup("##lui_dd")) {
        ImDrawList* pd = ImGui::GetWindowDrawList();
        for (int i = 0; i < count; ++i) {
            ImVec2 ia = ImGui::GetCursorScreenPos();
            float iw = ImGui::GetContentRegionAvail().x, ih = S(30);
            char idb[24]; snprintf(idb, sizeof(idb), "##ddi%d", i);
            if (ImGui::InvisibleButton(idb, ImVec2(iw, ih))) { *cur = i; changed = true; ImGui::CloseCurrentPopup(); }
            bool hov = ImGui::IsItemHovered() || ImGui::IsItemActive();
            if (hov || i == *cur) pd->AddRectFilled(ia, P(ia, iw, ih), i == *cur ? WithA(kLav, 150) : WithA(kLav, 60), S(10));
            Str it(items[i]);
            TxtL(pd, FBold(), S(11), ia, P(ia, iw, ih), S(10), kWhite, it.c());
        }
        ImGui::EndPopup();
    }
    ImGui::PopStyleColor();
    ImGui::PopStyleVar(4);
    ImGui::PopID();
    return changed;
}

// text box
inline bool InputPill(const char* hint, const char* id, char* buf, int bufSize, float w = 0) {
    ImDrawList* d = ImGui::GetWindowDrawList();
    if (w <= 0) w = ImGui::GetContentRegionAvail().x;
    float h = S(36);
    ImVec2 a = ImGui::GetCursorScreenPos(), b = P(a, w, h);
    ImGui::Dummy(ImVec2(w, h));
    d->AddRectFilled(a, b, kField, S(14));

    ImGui::SetCursorScreenPos(P(a, S(14), 0));
    ImGui::SetWindowFontScale(S(12.5f) / ImGui::GetFont()->FontSize);   // typed text size
    float fs = ImGui::GetFontSize();
    ImGui::PushStyleVar(ImGuiStyleVar_FramePadding, ImVec2(0, fmaxf(0.0f, (h - fs) * 0.5f)));
    ImGui::PushStyleColor(ImGuiCol_FrameBg, ImVec4(0, 0, 0, 0));
    ImGui::PushStyleColor(ImGuiCol_Text, ImGui::ColorConvertU32ToFloat4(kWhite));
    ImGui::SetNextItemWidth(w - S(28));
    bool changed = ImGui::InputText(id, buf, bufSize);
    bool active = ImGui::IsItemActive();
    ImGui::PopStyleColor(2);
    ImGui::PopStyleVar();
    ImGui::SetWindowFontScale(1.0f);
    if (!active && buf[0] == 0) {
        Str s(hint);
        TxtC(d, FBold(), S(11.5f), a, b, kWhite, s.c());
    }
    ImGui::SetCursorScreenPos(a);                       // close the row with a Dummy
    ImGui::Dummy(ImVec2(w, h));
    return changed;
}

// slider row:  [ ====o       ]  LABEL   value
inline bool SliderRow(const char* label, float* v, float vmin, float vmax, const char* fmt = "%.1f", float w = 0) {
    ImDrawList* d = ImGui::GetWindowDrawList();
    if (w <= 0) w = ImGui::GetContentRegionAvail().x;
    float h = S(42);
    ImVec2 a = ImGui::GetCursorScreenPos(), b = P(a, w, h);
    d->AddRectFilled(a, b, kRow, S(19));

    float th = S(26), kr = S(12);
    ImVec2 ta = P(a, S(8), (h - th) * 0.5f), tb = P(ta, w * 0.56f, th);
    ImGui::SetCursorScreenPos(P(ta, -S(4), -S(8)));
    ImGui::InvisibleButton(label, ImVec2(tb.x - ta.x + S(8), th + S(16)));
    bool changed = false;
    float span = (tb.x - ta.x) - kr * 2;
    if (ImGui::IsItemActive()) {
        float t = (ImGui::GetIO().MousePos.x - ta.x - kr) / span;
        t = t < 0 ? 0 : (t > 1 ? 1 : t);
        float nv = vmin + t * (vmax - vmin);
        if (nv != *v) { *v = nv; changed = true; }
    }
    float t = (vmax > vmin) ? (*v - vmin) / (vmax - vmin) : 0.0f;
    t = t < 0 ? 0 : (t > 1 ? 1 : t);
    float kx = ta.x + kr + t * span;
    d->AddRectFilled(ta, tb, IM_COL32(58, 60, 112, 255), th * 0.5f);
    d->AddRectFilled(ta, ImVec2(kx + kr, tb.y), kLav, th * 0.5f);
    d->AddCircleFilled(ImVec2(kx, ta.y + th * 0.5f + S(1.2f)), kr, IM_COL32(0, 0, 0, 60), 24);
    d->AddCircleFilled(ImVec2(kx, ta.y + th * 0.5f), kr, kWhite, 24);

    // label (two lines when long) + value
    char val[32]; snprintf(val, sizeof(val), fmt, *v);
    float rx0 = tb.x + S(14), rx1 = b.x - S(14);
    float vw = TSize(FBold(), S(15), val).x;
    Txt(d, FBold(), S(15), ImVec2(rx1 - vw, a.y + (h - S(15)) * 0.5f - S(1)), kWhite, val);
    Str s(label);
    float avail = rx1 - vw - S(8) - rx0;
    float lw = TSize(FBold(), S(8.5f), s.c()).x;
    if (lw <= avail) {
        Txt(d, FBold(), S(8.5f), ImVec2(rx1 - vw - S(8) - lw, a.y + (h - S(9)) * 0.5f), IM_COL32(215, 217, 244, 255), s.c());
    } else {
        char l1[192], l2[192];
        const char* mid = s.c() + strlen(s.c()) / 2; const char* sp = nullptr;
        for (const char* p = s.c(); *p; ++p) if (*p == ' ' && (!sp || fabsf((float)(p - mid)) < fabsf((float)(sp - mid)))) sp = p;
        if (sp) { size_t n1 = (size_t)(sp - s.c()); if (n1 > 191) n1 = 191; memcpy(l1, s.c(), n1); l1[n1] = 0; snprintf(l2, sizeof(l2), "%s", sp + 1); }
        else    { snprintf(l1, sizeof(l1), "%s", s.c()); l2[0] = 0; }
        float w1 = TSize(FBold(), S(8.5f), l1).x, w2 = TSize(FBold(), S(8.5f), l2).x, mx = w1 > w2 ? w1 : w2;
        float lx = rx1 - vw - S(8) - mx;
        Txt(d, FBold(), S(8.5f), ImVec2(lx, a.y + h * 0.5f - S(10.5f)), IM_COL32(215, 217, 244, 255), l1);
        Txt(d, FBold(), S(8.5f), ImVec2(lx, a.y + h * 0.5f + S(0.5f)), IM_COL32(215, 217, 244, 255), l2);
    }
    ImGui::SetCursorScreenPos(a);
    ImGui::Dummy(ImVec2(w, h));
    return changed;
}

// square picture tile (item grids).  returns true when clicked
inline bool ImageTile(const char* id, const Texture& tex, bool selected, float size = 0) {
    ImDrawList* d = ImGui::GetWindowDrawList();
    if (size <= 0) size = S(62);
    ImVec2 a = ImGui::GetCursorScreenPos(), b = P(a, size, size);
    bool clicked = ImGui::InvisibleButton(id, ImVec2(size, size));
    float t = Anim(ImGui::GetID(id) + 1, selected ? 1.0f : 0.0f, 16.0f);
    d->AddRectFilled(a, b, kField, S(13));
    DrawArt(d, tex, P(a, S(3), S(3)), P(b, -S(3), -S(3)), S(10), ImDrawFlags_RoundCornersAll, 0.5f);
    d->AddRect(a, b, Mix(WithA(kLav, 190), kWhite, t), S(13), 0, S(1.8f) + S(1.2f) * t);
    return clicked;
}

// ----------------------------------------------------------------------------
//  texture loading (iOS / Metal).  Only compiled in .mm files.
// ----------------------------------------------------------------------------
#ifdef __OBJC__
inline Texture LoadTexture(id<MTLDevice> device, NSData* data) {
    static NSMutableArray* keep = [NSMutableArray array];       // keeps textures alive
    Texture t;
    if (!device || !data) return t;
    MTKTextureLoader* loader = [[MTKTextureLoader alloc] initWithDevice:device];
    NSError* err = nil;
    id<MTLTexture> tex = [loader newTextureWithData:data options:@{
        MTKTextureLoaderOptionSRGB: @NO,
        MTKTextureLoaderOptionTextureUsage: @(MTLTextureUsageShaderRead),
        MTKTextureLoaderOptionTextureStorageMode: @(MTLStorageModeShared) } error:&err];
    if (!tex) return t;
    [keep addObject:tex];
    t.id = (__bridge ImTextureID)tex;
    t.size = ImVec2((float)tex.width, (float)tex.height);
    return t;
}
inline Texture LoadTextureFromFile(id<MTLDevice> device, NSString* path) {
    return LoadTexture(device, [NSData dataWithContentsOfFile:path]);
}
#endif

} // namespace LUI
