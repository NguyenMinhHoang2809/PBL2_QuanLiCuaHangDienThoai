#ifdef DUNG_SDL

#define SDL_MAIN_HANDLED
#include <SDL.h>
#include <SDL_ttf.h>

#include "TienIch.h"
#include <iostream>
#include <string>
#include <vector>
#include <cstdlib>

#ifdef _WIN32
#ifndef NOMINMAX
#define NOMINMAX
#endif
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#endif

using namespace std;

namespace {

const char* const TEN_DO_AN = "HOÀNG CỬU BẢO MOBILE";
const int RONG_CUA_SO = 640;
const int RONG_NUT = 460;
const int Y_NUT_DAU = 150;
const int LE_DUOI = 50;

const SDL_Color MAU_NEN_CUA_SO  = { 25, 25, 25, 255 };
const SDL_Color MAU_NUT_THUONG  = { 55, 55, 55, 255 };
const SDL_Color MAU_NUT_SANG    = { 255, 220, 0, 255 };
const SDL_Color MAU_TRANG       = { 255, 255, 255, 255 };
const SDL_Color MAU_DEN         = { 0, 0, 0, 255 };
const SDL_Color MAU_TIEU_DE_PHU = { 255, 220, 0, 255 };

SDL_Window*   G_CuaSo = nullptr;
SDL_Renderer* G_ButVe = nullptr;
TTF_Font*     G_FontTieuDe = nullptr;
TTF_Font*     G_FontTieuDePhu = nullptr;
TTF_Font*     G_FontNut = nullptr;
TTF_Font*     G_FontGoiY = nullptr;
bool G_DaThuKhoiTao = false;
bool G_SanSang = false;

TTF_Font* MoFont(int CoChu, bool Dam) {
    const char* DsFontDam[]    = { "C:/Windows/Fonts/segoeuib.ttf", "C:/Windows/Fonts/arialbd.ttf", "C:/Windows/Fonts/tahomabd.ttf" };
    const char* DsFontThuong[] = { "C:/Windows/Fonts/segoeui.ttf",  "C:/Windows/Fonts/arial.ttf",   "C:/Windows/Fonts/tahoma.ttf" };
    const char** Ds = Dam ? DsFontDam : DsFontThuong;
    for (int I = 0; I < 3; ++I) {
        TTF_Font* F = TTF_OpenFont(Ds[I], CoChu);
        if (F != nullptr) return F;
    }
    return nullptr;
}

void DonDepSDL() {
    TTF_Font** DsFont[] = { &G_FontTieuDe, &G_FontTieuDePhu, &G_FontNut, &G_FontGoiY };
    for (TTF_Font** F : DsFont) {
        if (*F) { TTF_CloseFont(*F); *F = nullptr; }
    }
    if (G_ButVe) { SDL_DestroyRenderer(G_ButVe); G_ButVe = nullptr; }
    if (G_CuaSo) { SDL_DestroyWindow(G_CuaSo); G_CuaSo = nullptr; }
    if (TTF_WasInit()) TTF_Quit();
    SDL_Quit();
}

bool KhoiTaoSDL() {
    if (G_DaThuKhoiTao) return G_SanSang;
    G_DaThuKhoiTao = true;

    SDL_SetMainReady();
    if (SDL_Init(SDL_INIT_VIDEO) != 0) {
        cerr << "[SDL] Khong khoi tao duoc: " << SDL_GetError() << "\n";
        return false;
    }
    if (TTF_Init() != 0) {
        cerr << "[SDL_ttf] Khong khoi tao duoc: " << TTF_GetError() << "\n";
        SDL_Quit();
        return false;
    }

    G_FontTieuDe    = MoFont(30, true);
    G_FontTieuDePhu = MoFont(20, true);
    G_FontNut       = MoFont(18, false);
    G_FontGoiY      = MoFont(14, false);
    if (!G_FontTieuDe || !G_FontTieuDePhu || !G_FontNut || !G_FontGoiY) {
        cerr << "[SDL_ttf] Khong tim thay font chu trong C:/Windows/Fonts\n";
        DonDepSDL();
        return false;
    }

    SDL_SetHint(SDL_HINT_RENDER_SCALE_QUALITY, "1");
    G_CuaSo = SDL_CreateWindow("HOANG CUU BAO MOBILE - PBL2",
                               SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED,
                               RONG_CUA_SO, 480, SDL_WINDOW_HIDDEN);
    if (!G_CuaSo) {
        cerr << "[SDL] Khong tao duoc cua so: " << SDL_GetError() << "\n";
        DonDepSDL();
        return false;
    }

    G_ButVe = SDL_CreateRenderer(G_CuaSo, -1, SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC);
    if (!G_ButVe) G_ButVe = SDL_CreateRenderer(G_CuaSo, -1, SDL_RENDERER_SOFTWARE);
    if (!G_ButVe) {
        cerr << "[SDL] Khong tao duoc renderer: " << SDL_GetError() << "\n";
        DonDepSDL();
        return false;
    }

    atexit(DonDepSDL);
    G_SanSang = true;
    return true;
}

struct VanBan {
    SDL_Texture* Texture = nullptr;
    int Rong = 0, Cao = 0;
};

VanBan TaoVanBan(TTF_Font* Font, const string& NoiDung, SDL_Color Mau) {
    VanBan Vb;
    if (NoiDung.empty()) return Vb;
    SDL_Surface* Be = TTF_RenderUTF8_Blended(Font, NoiDung.c_str(), Mau);
    if (!Be) return Vb;
    Vb.Texture = SDL_CreateTextureFromSurface(G_ButVe, Be);
    Vb.Rong = Be->w;
    Vb.Cao = Be->h;
    SDL_FreeSurface(Be);
    return Vb;
}

void HuyVanBan(VanBan& Vb) {
    if (Vb.Texture) SDL_DestroyTexture(Vb.Texture);
    Vb.Texture = nullptr;
}

void VeCanGiua(const VanBan& Vb, int TamX, int TamY) {
    if (!Vb.Texture) return;
    SDL_Rect ViTri = { TamX - Vb.Rong / 2, TamY - Vb.Cao / 2, Vb.Rong, Vb.Cao };
    SDL_RenderCopy(G_ButVe, Vb.Texture, nullptr, &ViTri);
}

void DatMau(SDL_Color M) {
    SDL_SetRenderDrawColor(G_ButVe, M.r, M.g, M.b, M.a);
}

} // namespace

int ChonMenu(const string& TieuDe, const vector<string>& CacMuc) {
    const int SoMuc = static_cast<int>(CacMuc.size());
    if (SoMuc == 0) return -1;
    if (!KhoiTaoSDL()) return ChonMenuConsole(TieuDe, CacMuc);

    ClearScreen();
    cout << "\n  >> Menu \"" << TieuDe << "\" dang hien thi o cua so do hoa...\n" << flush;

    int CaoNut = 46, KhoangCach = 12;
    SDL_Rect VungManHinh;
    int CaoCuaSo = Y_NUT_DAU + SoMuc * CaoNut + (SoMuc - 1) * KhoangCach + LE_DUOI;
    if (SDL_GetDisplayUsableBounds(0, &VungManHinh) == 0 && CaoCuaSo > VungManHinh.h - 40) {
        CaoNut = 36; KhoangCach = 6;
        CaoCuaSo = Y_NUT_DAU + SoMuc * CaoNut + (SoMuc - 1) * KhoangCach + LE_DUOI;
    }

    vector<SDL_Rect> CacNut(SoMuc);
    for (int I = 0; I < SoMuc; ++I) {
        CacNut[I] = { (RONG_CUA_SO - RONG_NUT) / 2, Y_NUT_DAU + I * (CaoNut + KhoangCach), RONG_NUT, CaoNut };
    }

    SDL_SetWindowSize(G_CuaSo, RONG_CUA_SO, CaoCuaSo);
    SDL_SetWindowPosition(G_CuaSo, SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED);
    SDL_ShowWindow(G_CuaSo);
    SDL_RaiseWindow(G_CuaSo);

    VanBan VbTenDoAn = TaoVanBan(G_FontTieuDe, TEN_DO_AN, MAU_TRANG);
    VanBan VbTieuDe  = TaoVanBan(G_FontTieuDePhu, TieuDe, MAU_TIEU_DE_PHU);
    vector<VanBan> VbThuong(SoMuc), VbSang(SoMuc);
    for (int I = 0; I < SoMuc; ++I) {
        VbThuong[I] = TaoVanBan(G_FontNut, CacMuc[I], MAU_TRANG);
        VbSang[I]   = TaoVanBan(G_FontNut, CacMuc[I], MAU_DEN);
    }

    auto TimNut = [&](int X, int Y) -> int {
        SDL_Point Diem = { X, Y };
        for (int I = 0; I < SoMuc; ++I) {
            if (SDL_PointInRect(&Diem, &CacNut[I])) return I;
        }
        return -1;
    };

    int ChuotX = 0, ChuotY = 0;
    SDL_GetMouseState(&ChuotX, &ChuotY);
    int DangChon = TimNut(ChuotX, ChuotY);

    auto VeManHinh = [&]() {
        DatMau(MAU_NEN_CUA_SO);
        SDL_RenderClear(G_ButVe);

        VeCanGiua(VbTenDoAn, RONG_CUA_SO / 2, 50);
        VeCanGiua(VbTieuDe, RONG_CUA_SO / 2, 98);

        for (int I = 0; I < SoMuc; ++I) {
            bool Sang = (I == DangChon);
            DatMau(Sang ? MAU_NUT_SANG : MAU_NUT_THUONG);
            SDL_RenderFillRect(G_ButVe, &CacNut[I]);
            DatMau(MAU_TRANG);
            SDL_RenderDrawRect(G_ButVe, &CacNut[I]);
            VeCanGiua(Sang ? VbSang[I] : VbThuong[I],
                      CacNut[I].x + CacNut[I].w / 2, CacNut[I].y + CacNut[I].h / 2);
        }

        SDL_RenderPresent(G_ButVe);
    };

    int KetQua = -1;
    bool CanVeLai = true;
    while (KetQua < 0) {
        if (CanVeLai) { VeManHinh(); CanVeLai = false; }

        SDL_Event E;
        if (!SDL_WaitEvent(&E)) continue;

        switch (E.type) {
            case SDL_QUIT:
                KetQua = SoMuc - 1;
                break;
            case SDL_WINDOWEVENT:
                if (E.window.event == SDL_WINDOWEVENT_CLOSE) KetQua = SoMuc - 1;
                else if (E.window.event == SDL_WINDOWEVENT_EXPOSED) CanVeLai = true;
                break;
            case SDL_MOUSEMOTION: {
                int ViTri = TimNut(E.motion.x, E.motion.y);
                if (ViTri != DangChon) { DangChon = ViTri; CanVeLai = true; }
                break;
            }
            case SDL_MOUSEBUTTONDOWN:
                if (E.button.button == SDL_BUTTON_LEFT) {
                    int ViTri = TimNut(E.button.x, E.button.y);
                    if (ViTri >= 0) KetQua = ViTri;
                }
                break;
            case SDL_KEYDOWN:
                switch (E.key.keysym.sym) {
                    case SDLK_UP:
                        DangChon = (DangChon <= 0) ? SoMuc - 1 : DangChon - 1;
                        CanVeLai = true;
                        break;
                    case SDLK_DOWN:
                        DangChon = (DangChon < 0 || DangChon >= SoMuc - 1) ? 0 : DangChon + 1;
                        CanVeLai = true;
                        break;
                    case SDLK_RETURN:
                    case SDLK_KP_ENTER:
                        if (DangChon >= 0) KetQua = DangChon;
                        break;
                    case SDLK_ESCAPE:
                        KetQua = SoMuc - 1;
                        break;
                    default:
                        break;
                }
                break;
            default:
                break;
        }
    }

    HuyVanBan(VbTenDoAn);
    HuyVanBan(VbTieuDe);
    for (int I = 0; I < SoMuc; ++I) {
        HuyVanBan(VbThuong[I]);
        HuyVanBan(VbSang[I]);
    }

    SDL_HideWindow(G_CuaSo);
    SDL_PumpEvents();

#ifdef _WIN32
    HWND HConsole = GetConsoleWindow();
    if (HConsole) {
        ShowWindow(HConsole, SW_RESTORE);
        SetForegroundWindow(HConsole);
    }
    FlushConsoleInputBuffer(GetStdHandle(STD_INPUT_HANDLE));
#endif
    ClearScreen();

    return KetQua;
}

#endif // DUNG_SDL
