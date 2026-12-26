// DS Y PKLab — Nintendo DS entry point (DS Y Ecosystem fork of PKTool, GPLv3).
//
// Hardware glue only: sets up two 16-bit bitmap backgrounds, inherits DS Dark /
// DS Light and gamesFolder from /_pico/config.json on DSpico, feeds buttons and
// touch input to ui::App and copies its canvases to VRAM.

#include <dirent.h>
#include <fat.h>
#include <filesystem.h>
#include <malloc.h>
#include <nds.h>
#include <sys/stat.h>
#include <unistd.h>

#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <new>
#include <string>
#include <vector>

#include "ds/app/app.h"
#include "ds/app/ui_common.h"
#include "ds/gfx/canvas.h"

using namespace pktool;

namespace {

constexpr size_t kScreenBytes = gfx::kScreenWidth * gfx::kScreenHeight * sizeof(uint16_t);

uint16_t g_topBuffer[gfx::kScreenWidth * gfx::kScreenHeight] __attribute__((aligned(32)));
uint16_t g_bottomBuffer[gfx::kScreenWidth * gfx::kScreenHeight] __attribute__((aligned(32)));

bool dirExists(const char* path) {
    DIR* d = opendir(path);
    if (d != nullptr) {
        closedir(d);
        return true;
    }
    return false;
}

bool fileExists(const char* path) {
    struct stat st{};
    return stat(path, &st) == 0 && S_ISREG(st.st_mode);
}

std::string readPicoConfigText() {
    FILE* f = std::fopen("/_pico/config.json", "rb");
    if (f == nullptr) return {};
    char buf[1024];
    size_t n = std::fread(buf, 1, sizeof(buf) - 1, f);
    std::fclose(f);
    buf[n] = '\0';
    return std::string(buf, n);
}

bool loadDarkThemeFromPico(const std::string& cfg) {
    if (cfg.empty()) return true;  // default DS Dark
    if (cfg.find("\"light\"") != std::string::npos || cfg.find("\"Light\"") != std::string::npos ||
        cfg.find("\"DS Light\"") != std::string::npos) {
        return false;
    }
    return true;
}

std::string loadGamesFolderFromPico(const std::string& cfg) {
    auto extractKey = [&](const char* key) -> std::string {
        std::string needle = std::string("\"") + key + "\"";
        size_t p = cfg.find(needle);
        if (p == std::string::npos) return {};
        p = cfg.find(':', p + needle.size());
        if (p == std::string::npos) return {};
        p = cfg.find('"', p + 1);
        if (p == std::string::npos) return {};
        size_t e = cfg.find('"', p + 1);
        if (e == std::string::npos || e <= p + 1) return {};
        std::string val = cfg.substr(p + 1, e - p - 1);
        if (!val.empty() && val[0] != '/') val = "/" + val;
        return val;
    };

    std::string pref = extractKey("gamesFolder");
    if (pref.empty()) pref = extractKey("romsFolder");
    if (!pref.empty() && dirExists(pref.c_str())) return pref;
    if (dirExists("/roms")) return "/roms";
    if (dirExists("/games")) return "/games";
    if (dirExists("/nds")) return "/nds";
    return "/";
}

class GbaSlot final : public saves::gba::Bus {
public:
    bool open() override {
        if (!gbacartOpen()) return false;
        gbacartSetTiming(GBA_WAIT_SRAM_MASK, GBA_WAIT_SRAM_18);
        return true;
    }
    void close() override { gbacartClose(); }
    uint8_t readRom(uint32_t offset) override {
        const uint16_t word = reinterpret_cast<volatile uint16_t*>(GBAROM)[offset >> 1];
        return static_cast<uint8_t>((offset & 1) ? word >> 8 : word & 0xFF);
    }
    uint8_t readSave(uint16_t offset) override { return reinterpret_cast<volatile uint8_t*>(SRAM)[offset]; }
    void writeSave(uint16_t offset, uint8_t value) override { reinterpret_cast<volatile uint8_t*>(SRAM)[offset] = value; }
};

GbaSlot g_gbaSlot;

void applyFade(int alpha) {
    if (alpha <= 0) {
        REG_BLDCNT = 0;
        REG_BLDCNT_SUB = 0;
        return;
    }
    const int evb = alpha / 2;
    const uint16_t weights = static_cast<uint16_t>((16 - evb) | (evb << 8));
    REG_BLDCNT = BLEND_ALPHA | BLEND_SRC_BG3 | BLEND_DST_BACKDROP;
    REG_BLDCNT_SUB = BLEND_ALPHA | BLEND_SRC_BG3 | BLEND_DST_BACKDROP;
    REG_BLDALPHA = weights;
    REG_BLDALPHA_SUB = weights;
}

void present(uint16_t* topVram, uint16_t* bottomVram) {
    DC_FlushRange(g_topBuffer, kScreenBytes);
    DC_FlushRange(g_bottomBuffer, kScreenBytes);
    dmaCopy(g_topBuffer, topVram, kScreenBytes);
    dmaCopy(g_bottomBuffer, bottomVram, kScreenBytes);
}

size_t freeMemory() {
    struct mallinfo info = mallinfo();
    return static_cast<size_t>(info.fordblks) + static_cast<size_t>(getHeapLimit() - getHeapEnd());
}

void readBatteryStatus(int& outBars, bool& outCharging) {
    uint32_t lvl = getBatteryLevel();
    outCharging = (lvl & BIT(7)) != 0;
    uint32_t raw = lvl & 0x0Fu;
    if (isDSiMode()) {
        if (raw >= 15)      outBars = 4;
        else if (raw >= 11) outBars = 3;
        else if (raw >= 7)  outBars = 2;
        else                outBars = 1;
    } else {
        outBars = (raw > 1) ? 4 : 1;
    }
}

void onOutOfMemory() {
    fatUnmount("sd");
    fatUnmount("fat");
    consoleDemoInit();
    iprintf("DS Y PKLab ran out of memory.\n\nNothing more was written.\nPress any button to exit.\n");
    for (;;) {
        swiWaitForVBlank();
        scanKeys();
        if (keysDown()) break;
    }
    std::exit(1);
}

}  // namespace

int main() {
    std::set_new_handler(onOutOfMemory);
    videoSetMode(MODE_5_2D);
    videoSetModeSub(MODE_5_2D);
    vramSetBankA(VRAM_A_MAIN_BG);
    vramSetBankC(VRAM_C_SUB_BG);
    int topBg = bgInit(3, BgType_Bmp16, BgSize_B16_256x256, 0, 0);
    int bottomBg = bgInitSub(3, BgType_Bmp16, BgSize_B16_256x256, 0, 0);
    uint16_t* topVram = bgGetGfxPtr(topBg);
    uint16_t* bottomVram = bgGetGfxPtr(bottomBg);

    gfx::Canvas top(g_topBuffer);
    gfx::Canvas bottom(g_bottomBuffer);

    // Minimalist DS Dark boot splash while SD card mounts.
    top.clear(gfx::rgb(21, 23, 28));
    bottom.clear(gfx::rgb(21, 23, 28));
    top.text(gfx::kFontLarge, 0, 80, gfx::kScreenWidth, gfx::Align::Center, "DS Y PKLab", gfx::rgb(238, 240, 246));
    top.text(gfx::kFontSmall, 0, 100, gfx::kScreenWidth, gfx::Align::Center, "Mounting SD card...",
             gfx::rgb(148, 156, 172));
    present(topVram, bottomVram);

    ui::Config config;
    config.storageReady = fatInitDefault();
    config.freeMemory = freeMemory;
    config.batteryStatus = readBatteryStatus;

    // On DSpico in DSi mode, explicitly prefer fat:/ (flashcart microSD) over sd:/ (console SD).
    if (config.storageReady && (dirExists("fat:/_pico") || dirExists("fat:/roms"))) {
        chdir("fat:/");
    }

    char sdRoot[64] = "/";
    if (getcwd(sdRoot, sizeof(sdRoot)) == nullptr) {
        sdRoot[0] = '/';
        sdRoot[1] = '\0';
    }
    bool nitroReady = nitroFSInit(nullptr);
    chdir(sdRoot);

    if (config.storageReady) {
        std::string picoCfg = readPicoConfigText();
        config.darkTheme = loadDarkThemeFromPico(picoCfg);
        config.scanRoot = loadGamesFolderFromPico(picoCfg);
        config.fallbackScanRoot = "/";

        // Keep existing /PKTOOL data untouched if already present; otherwise store cleanly in /_pico/pklab.
        if (fileExists("/PKTOOL/bank.bin") || fileExists("/PKTOOL/settings.ini")) {
            config.dataDir = "/PKTOOL";
        } else {
            config.dataDir = "/_pico/pklab";
        }
    }

    ui::detail::applyTheme(config.darkTheme);

    if (nitroReady) {
        config.spriteDirs.push_back("nitro:/sprites");
        config.assetDirs.push_back("nitro:/");
    }
    config.spriteDirs.push_back(config.dataDir + "/sprites");
    config.spriteDirs.push_back("/PKTOOL/sprites");
    config.assetDirs.push_back(config.dataDir);
    config.assetDirs.push_back("/PKTOOL");
    config.hardwareFade = true;
    if (!isDSiMode()) {
        config.gbaSlot = &g_gbaSlot;
    }

    BG_PALETTE[0] = ui::detail::kBackground & 0x7FFF;
    BG_PALETTE_SUB[0] = ui::detail::kBackground & 0x7FFF;
    ui::App app(config);

    keysSetRepeat(15, 3);
    while (pmMainLoop()) {
        BG_PALETTE[0] = ui::detail::kBackground & 0x7FFF;
        BG_PALETTE_SUB[0] = ui::detail::kBackground & 0x7FFF;

        if (app.needsRedraw()) {
            app.draw(top, bottom);
            swiWaitForVBlank();
            present(topVram, bottomVram);
        } else {
            swiWaitForVBlank();
        }
        applyFade(app.fadeAlpha());

        scanKeys();
        ui::Input input;
        input.pressed = keysDown();
        input.repeated = keysDownRepeat();
        if (input.pressed & KEY_TOUCH) {
            touchPosition touch;
            touchRead(&touch);
            input.touched = true;
            input.touchX = touch.px;
            input.touchY = touch.py;
        }
        input.pressed &= 0x0FFF;
        input.repeated &= 0x0FFF;
        if (!app.update(input)) {
            break;
        }
    }
    return 0;
}
