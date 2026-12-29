/*
 * smartyGME - menu utama (Versi 1: tampilan menu saja)
 */

#include <stdint.h>
#include <stddef.h>
#include <psxgpu.h>
#include <psxpad.h>

#define SCREEN_XRES 320
#define SCREEN_YRES 240
#define OT_LENGTH   16
#define BUF_LENGTH  8192

typedef struct {
	DISPENV disp_env;
	DRAWENV draw_env;
	uint32_t ot[OT_LENGTH];
	uint8_t  buffer[BUF_LENGTH];
} RenderBuffer;

typedef struct {
	RenderBuffer buffers[2];
	uint8_t      *next_packet;
	int          active_buffer;
} RenderContext;

static const char *MENU_ITEMS[] = {
	"Musik",
	"Video",
	"Aplikasi"
};
#define MENU_COUNT 3

static uint8_t pad_buff[2][34];

void setup_context(RenderContext *ctx) {
	SetDefDrawEnv(&(ctx->buffers[0].draw_env), 0, 0, SCREEN_XRES, SCREEN_YRES);
	SetDefDispEnv(&(ctx->buffers[0].disp_env), 0, 0, SCREEN_XRES, SCREEN_YRES);
	SetDefDrawEnv(&(ctx->buffers[1].draw_env), 0, SCREEN_YRES, SCREEN_XRES, SCREEN_YRES);
	SetDefDispEnv(&(ctx->buffers[1].disp_env), 0, SCREEN_YRES, SCREEN_XRES, SCREEN_YRES);

	setRGB0(&(ctx->buffers[0].draw_env), 20, 20, 60);
	setRGB0(&(ctx->buffers[1].draw_env), 20, 20, 60);
	ctx->buffers[0].draw_env.isbg = 1;
	ctx->buffers[1].draw_env.isbg = 1;

	ctx->active_buffer = 0;
	ctx->next_packet   = ctx->buffers[0].buffer;
	ClearOTagR(ctx->buffers[0].ot, OT_LENGTH);

	SetDispMask(1);
}

void flip_buffers(RenderContext *ctx) {
	DrawSync(0);
	VSync(0);

	RenderBuffer *draw_buffer = &(ctx->buffers[ctx->active_buffer]);
	RenderBuffer *disp_buffer = &(ctx->buffers[ctx->active_buffer ^ 1]);

	PutDispEnv(&(disp_buffer->disp_env));
	DrawOTagEnv(&(draw_buffer->ot[OT_LENGTH - 1]), &(draw_buffer->draw_env));

	ctx->active_buffer ^= 1;
	ctx->next_packet    = disp_buffer->buffer;
	ClearOTagR(disp_buffer->ot, OT_LENGTH);
}

void draw_text(RenderContext *ctx, int x, int y, const char *text) {
	RenderBuffer *buffer = &(ctx->buffers[ctx->active_buffer]);
	ctx->next_packet = (uint8_t *) FntSort(&(buffer->ot[0]), ctx->next_packet, x, y, text);
}

int main(int argc, const char **argv) {
	ResetGraph(0);
	FntLoad(960, 0);

	RenderContext ctx;
	setup_context(&ctx);

	PadInit(0);
	PadInitDirect(pad_buff[0], pad_buff[1]);

	int selected = 0;
	int prev_held = 0;

	for (;;) {
		PADTYPE *pad = (PADTYPE *) pad_buff[0];
		int held = 0;

		if (pad->stat == 0) {
			held = pad->btn;
		}

		int pressed = (~held) & (~prev_held);
		prev_held = held;

		if (!(held & PAD_UP) && !(prev_held & PAD_UP)) {
			// tombol dilepas setelah ditekan -> handled di bawah dengan cara sederhana
		}

		// Deteksi tombol baru ditekan (edge sederhana)
		static int last_held = 0xFFFF;
		int just_pressed = (last_held & ~held);
		last_held = held;

		if (just_pressed & PAD_UP) {
			selected = (selected - 1 + MENU_COUNT) % MENU_COUNT;
		}
		if (just_pressed & PAD_DOWN) {
			selected = (selected + 1) % MENU_COUNT;
		}

		draw_text(&ctx, 90, 20, "smartyGME");

		for (int i = 0; i < MENU_COUNT; i++) {
			char line[32];
			if (i == selected) {
				line[0] = '>'; line[1] = ' ';
			} else {
				line[0] = ' '; line[1] = ' ';
			}
			int j = 2, k = 0;
			while (MENU_ITEMS[i][k]) {
				line[j++] = MENU_ITEMS[i][k++];
			}
			line[j] = 0;
			draw_text(&ctx, 60, 70 + i * 20, line);
		}

		draw_text(&ctx, 40, 220, "Atas/Bawah: pilih");

		flip_buffers(&ctx);
	}

	return 0;
}
