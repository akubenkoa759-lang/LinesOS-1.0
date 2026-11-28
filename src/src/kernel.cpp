#include <stdint.h>

struct MultibootInfo {
    uint32_t flags;
    uint32_t mem_lower;
    uint32_t mem_upper;
    uint32_t boot_device;
    uint32_t cmdline;
    uint32_t mods_count;
    uint32_t mods_addr;
    uint32_t syms[4];
    uint32_t mmap_length;
    uint32_t mmap_addr;
    uint32_t drives_length;
    uint32_t drives_addr;
    uint32_t config_table;
    uint32_t boot_loader_name;
    uint32_t apm_table;
    uint32_t vbe_control_info;
    uint32_t vbe_mode_info;
    uint16_t vbe_mode;
    uint16_t vbe_interface_seg;
    uint16_t vbe_interface_off;
    uint16_t vbe_interface_len;
    uint64_t framebuffer_addr;
    uint32_t framebuffer_pitch;
    uint32_t framebuffer_width;
    uint32_t framebuffer_height;
    uint8_t  framebuffer_bpp;
} __attribute__((packed));

class LinesCanvas {
private:
    uint32_t* fb;
    uint32_t width;
    uint32_t height;
    uint32_t pitch;

    int abs(int x) { return x < 0 ? -x : x; }

public:
    LinesCanvas(MultibootInfo* mb) {
        fb = reinterpret_cast<uint32_t*>(static_cast<uintptr_t>(mb->framebuffer_addr));
        width = mb->framebuffer_width;
        height = mb->framebuffer_height;
        pitch = mb->framebuffer_pitch / 4;
    }

    void PutPixel(int x, int y, uint32_t color) {
        if (x >= 0 && x < (int)width && y >= 0 && y < (int)height) {
            fb[y * pitch + x] = color;
        }
    }

    void Clear(uint32_t color) {
        for (uint32_t y = 0; y < height; y++) {
            for (uint32_t x = 0; x < width; x++) {
                fb[y * pitch + x] = color;
            }
        }
    }

    void DrawLine(int x0, int y0, int x1, int y1, uint32_t color) {
        int dx = abs(x1 - x0), sx = x0 < x1 ? 1 : -1;
        int dy = -abs(y1 - y0), sy = y0 < y1 ? 1 : -1;
        int err = dx + dy, e2;

        while (true) {
            PutPixel(x0, y0, color);
            if (x0 == x1 && y0 == y1) break;
            e2 = 2 * err;
            if (e2 >= dy) { err += dy; x0 += sx; }
            if (e2 <= dx) { err += dx; y0 += sy; }
        }
    }

    void FillRect(int x, int y, int w, int h, uint32_t color) {
        for (int j = y; j < y + h; j++) {
            for (int i = x; i < x + w; i++) {
                PutPixel(i, j, color);
            }
        }
    }

    void DrawTaskLine(int y, int height_px, uint32_t accent_color, bool active) {
        uint32_t bg = active ? 0x1A222D : 0x12171E;
        FillRect(40, y, width - 80, height_px, bg);
        FillRect(40, y, 6, height_px, accent_color);
        DrawLine(40, y, width - 40, y, accent_color);
        DrawLine(40, y + height_px, width - 40, y + height_px, 0x2A3544);
    }
};

extern "C" void kernel_main(MultibootInfo* mb) {
    LinesCanvas screen(mb);

    screen.Clear(0x0B0E14);

    // Навигационная «Линия жизни»
    screen.DrawLine(0, 32, 800, 32, 0x00FFA3);
    screen.DrawLine(0, 33, 800, 33, 0x008855);

    // 3 интерактивные «Линии-программы»
    screen.DrawTaskLine(70,  140, 0x00FFA3, true);
    screen.DrawTaskLine(230, 140, 0x38BDF8, false);
    screen.DrawTaskLine(390, 140, 0xF472B6, false);

    // Геометрический курсор-ромб LinesOS
    int cx = 400, cy = 300;
    screen.DrawLine(cx, cy - 10, cx + 10, cy, 0xFFFFFF);
    screen.DrawLine(cx + 10, cy, cx, cy + 10, 0xFFFFFF);
    screen.DrawLine(cx, cy + 10, cx - 10, cy, 0xFFFFFF);
    screen.DrawLine(cx - 10, cy, cx, cy - 10, 0xFFFFFF);

    while (true) {
        asm volatile("hlt");
    }
}
