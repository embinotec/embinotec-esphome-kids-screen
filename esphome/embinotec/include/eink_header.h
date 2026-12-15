#pragma once
#include "esphome.h"

// sd_state: -1 = Icon ausblenden, 0 = Karte fehlt/Fehler, 1 = Karte ok
inline void draw_header(esphome::display::Display &it,
                        esphome::font::Font *f_title,
                        esphome::font::Font *f_icons,
                        esphome::font::Font *f_small,
                        const char *title,
                        bool wifi_connected, float rssi_value,
                        int sd_state,
                        float voltage_volts, float level_percent,
                        bool is_charging) {
  using esphome::display::TextAlign;
  const auto WHITE = esphome::Color(255, 255, 255);
  const auto BLACK = esphome::Color(0, 0, 0);

  // Titel und Trennlinie
  it.print(0, 0, f_title, BLACK, title);
  it.line(3, 40, it.get_width(), 40, BLACK);

  // WLAN-Balken oben rechts
  int wifi_rssi = -100;
  if (wifi_connected && !std::isnan(rssi_value)) wifi_rssi = (int) rssi_value;
  int wifi_bars = 0;
  if (wifi_rssi > -55) wifi_bars = 4;
  else if (wifi_rssi > -65) wifi_bars = 3;
  else if (wifi_rssi > -75) wifi_bars = 2;
  else if (wifi_rssi > -85) wifi_bars = 1;

  int bar_width = 8, bar_gap = 3;
  int bar_origin_x = it.get_width() - 4 * (bar_width + bar_gap) - 10;
  int bar_baseline_y = 32;
  if (!wifi_connected) {
    it.line(bar_origin_x, bar_baseline_y - 20, bar_origin_x + 24, bar_baseline_y, BLACK);
    it.line(bar_origin_x, bar_baseline_y, bar_origin_x + 24, bar_baseline_y - 20, BLACK);
  } else {
    for (int i = 0; i < 4; i++) {
      int h = 6 + i * 5;
      int x = bar_origin_x + i * (bar_width + bar_gap);
      if (i < wifi_bars) it.filled_rectangle(x, bar_baseline_y - h, bar_width, h, BLACK);
      else it.rectangle(x, bar_baseline_y - h, bar_width, h, BLACK);
    }
  }

  // SD-Karten-Status
  int sd_icon_x = it.get_width() - 4 * (bar_width + bar_gap) - 50;
  int sd_icon_y = 5;
  if (sd_state >= 0) {
    int icon_width = 0, icon_x_offset = 0, icon_baseline = 0, icon_height = 0;
    f_icons->measure("\U000F07DC", &icon_width, &icon_x_offset, &icon_baseline, &icon_height);
    if (sd_state > 0) {
      it.print(sd_icon_x, sd_icon_y, f_icons, BLACK, "\U000F07DC");
    } else {
      it.filled_rectangle(sd_icon_x - 2, sd_icon_y - 2, icon_width + 4, icon_height + 4, BLACK);
      it.print(sd_icon_x, sd_icon_y, f_icons, WHITE, "\U000F07DC");
    }
  }

  // Batterieanzeige (links neben dem SD-Icon)
  if (voltage_volts > 100.0f) voltage_volts /= 1000.0f;   // falls mV geliefert werden
  const char *battery_icon;
  bool show_percentage = false;
  if (std::isnan(voltage_volts)) {
    battery_icon = "\U000F0091";                          // noch kein Messwert
  } else if (voltage_volts < 2.5f) {
    battery_icon = "\U000F125D";                          // kein Akku erkannt
  } else {
    static const char *const icons_discharging[11] = {
        "\U000F0083", "\U000F007A", "\U000F007B", "\U000F007C", "\U000F007D", "\U000F007E",
        "\U000F007F", "\U000F0080", "\U000F0081", "\U000F0082", "\U000F0079"};
    static const char *const icons_charging[11] = {
        "\U000F089F", "\U000F089C", "\U000F0086", "\U000F0087", "\U000F0088", "\U000F089D",
        "\U000F0089", "\U000F089E", "\U000F008A", "\U000F008B", "\U000F0085"};
    int idx = std::isnan(level_percent) ? 0 : (int) ((level_percent + 5.0f) / 10.0f);
    if (idx < 0) idx = 0;
    if (idx > 10) idx = 10;
    battery_icon = is_charging ? icons_charging[idx] : icons_discharging[idx];
    show_percentage = !std::isnan(level_percent);
  }
  int battery_icon_x = sd_icon_x - 40;
  it.print(battery_icon_x, 5, f_icons, BLACK, battery_icon);
  if (show_percentage)
    it.printf(battery_icon_x - 4, 10, f_small, BLACK, TextAlign::TOP_RIGHT, "%.0f%%", level_percent);
}
// page_index: 0-basiert, page_count: Gesamtzahl der Seiten
inline void draw_footer(esphome::display::Display &it,
                        esphome::font::Font *f_text,
                        const char *version,
                        int page_index, int page_count,
                        float temperature) {
  using esphome::display::TextAlign;
  const auto BLACK = esphome::Color(0, 0, 0);
  const int w = it.get_width();
  const int line_y = 444;
  const int text_y = 453;

  it.line(3, line_y, w, line_y, BLACK);

  // links: Firmware-Version
  it.printf(8, text_y, f_text, BLACK, "%s", version);

  // Mitte: Seitenpunkte
  const int radius = 6, spacing = 24, cy = 464;
  for (int i = 0; i < page_count; i++) {
    int cx = w / 2 + (int) ((i - (page_count - 1) / 2.0f) * spacing);
    if (i == page_index) it.filled_circle(cx, cy, radius, BLACK);
    else it.circle(cx, cy, radius, BLACK);
  }

  // rechts: Temperatur
  char buf[16];
  if (std::isnan(temperature)) {
    snprintf(buf, sizeof(buf), "--,- °C");
  } else {
    snprintf(buf, sizeof(buf), "%.1f °C", temperature);
    for (char *p = buf; *p; p++) if (*p == '.') *p = ',';
  }
  it.printf(w - 8, text_y, f_text, BLACK, TextAlign::TOP_RIGHT, "%s", buf);
}