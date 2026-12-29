// SPDX-License-Identifier: MIT
// Copyright (c) 2026 The RadioFoundry Authors
#include <stdlib.h>
#include <stdio.h>
#include "sim/ui_sim.h"
#include "ui/ui_app.h"
#include "ui/gfx.h"

#define CHECK(expr) do { if (!(expr)) { fprintf(stderr, "Failed line %d, %s\n", __LINE__, #expr); exit(1); } } while (0)

static color_t frame[320][320];

// A second draw without a tick takes the full redraw path.
static void compare_frame(void)
{
	gfx_flush();
	for (int y = 0; y < gfx_height(); ++y)
		for (int x = 0; x < gfx_width(); ++x)
			frame[y][x] = gfx_get_pixel(x, y);
	ui_app_draw();
	gfx_flush();
	for (int y = 0; y < gfx_height(); ++y)
		for (int x = 0; x < gfx_width(); ++x)
			CHECK(frame[y][x] == gfx_get_pixel(x, y));
}

static void compare(void)
{
	ui_app_draw();
	compare_frame();
}

static int volume_bar(void)
{
	ui_app_status_t status;
	ui_app_status(&status);
	return status.volbar;
}

static void check_knob(radio_mode_t mode)
{
	sim_reset(sim_geom_find("240x320i10x5"), SIM_MAP_K);
	radio_view_t v;
	radio_get_view(&v);
	v.ch.mode = mode;
	v.volume_src = RVOL_KNOB;
	v.volume = v.volume_knob = 25;
	ui_app_tick(&v, 3000);
	ui_app_draw();
	v.volume = v.volume_knob = 50;
	CHECK(ui_app_tick(&v, 3100));
	ui_app_draw();
	CHECK(volume_bar() == 8);
	v.state = RS_TX;
	CHECK(ui_app_tick(&v, 3200));
	ui_app_draw();
	CHECK(volume_bar() == -1);
	ui_app_take_wake();
	for (int i = 0; i <= 100; ++i) {
		v.volume = v.volume_knob = i;
		bool redraw = ui_app_tick(&v, 3201 + i);
		CHECK(volume_bar() == -1 && !ui_app_take_wake());
		if (mode == RADIO_MODE_FM)
			CHECK(!redraw);
	}
	v.state = RS_IDLE;
	ui_app_tick(&v, 3400);
	ui_app_draw();
	CHECK(volume_bar() == -1);
	v.volume = v.volume_knob = 25;
	CHECK(ui_app_tick(&v, 3500));
	CHECK(volume_bar() == 4 && ui_app_take_wake());
}

int main(void)
{
	check_knob(RADIO_MODE_FM);
	check_knob(RADIO_MODE_DMR);
	check_knob(RADIO_MODE_P25);
	check_knob(RADIO_MODE_NXDN);
	check_knob(RADIO_MODE_YSF);
	sim_reset(sim_geom_find("240x320i10x5"), SIM_MAP_K);
	radio_view_t v;
	radio_get_view(&v);
	v.state = RS_TX;
	v.ch.mode = RADIO_MODE_FM;
	v.tot_s = 120;
	uint32_t now = 3000;
	CHECK(ui_app_tick(&v, now));
	compare();
	for (unsigned i = 1; i <= 120; i++) {
		v.tx_elapsed_ms += 500;
		CHECK(!ui_app_tick(&v, now += 500));
		v.tx_elapsed_ms += 500;
		CHECK(ui_app_tick(&v, now += 500));
		compare();
	}
	v.tot_warning = true;
	CHECK(ui_app_tick(&v, ++now));
	compare();
	v.tot_warning = false;
	ui_app_tick(&v, now += 1000);
	compare();
	v.ch.mode = RADIO_MODE_DMR;
	CHECK(ui_app_tick(&v, ++now));
	compare();
	CHECK(ui_app_tick(&v, now += 500));
	char err[128];
	sim_reset(sim_geom_find("240x320i10x5"), SIM_MAP_K);
	CHECK(sim_run("down wait:2000 pttdown wait:1000", err, sizeof err));
	radio_get_view(&v);
	CHECK(v.state == RS_TX && v.ch.mode == RADIO_MODE_FM);
	CHECK(sim_run("battery:76", err, sizeof err));
	compare_frame();
	CHECK(sim_run("battery:100", err, sizeof err));
	compare_frame();
	CHECK(sim_run("battery:12", err, sizeof err));
	compare_frame();
	CHECK(sim_run("pttup wait:500", err, sizeof err));
	radio_get_view(&v);
	CHECK(v.state != RS_TX);
	compare_frame();
	puts("FM clock, countdown, warning, battery, PTT release and mode transition passed");
	return 0;
}
