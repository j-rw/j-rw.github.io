#include "MinimalMistakesWatchFace.h"

#include <TimeLib.h>

#include "Fonts/FreeMono9pt7b.h"
#include "Fonts/FreeSansBold12pt7b.h"
#include "Fonts/FreeSansBold24pt7b.h"

namespace {

constexpr int16_t kDisplayWidth = 200;
constexpr int16_t kDisplayHeight = 200;

constexpr const char* kWeekdays[] = {"SUN", "MON", "TUE", "WED",
                                     "THU", "FRI", "SAT"};
constexpr const char* kMonths[] = {"JAN", "FEB", "MAR", "APR", "MAY", "JUN",
                                   "JUL", "AUG", "SEP", "OCT", "NOV", "DEC"};

}  // namespace

MinimalMistakesWatchFace::MinimalMistakesWatchFace(
    const watchySettings& settings)
    : Watchy(settings) {}

void MinimalMistakesWatchFace::drawWatchFace() {
  display.setFullWindow();
  display.fillScreen(GxEPD_WHITE);
  display.drawRect(0, 0, kDisplayWidth, kDisplayHeight, GxEPD_BLACK);
  display.setTextColor(GxEPD_BLACK);
  display.setTextWrap(false);

  drawHeader();
  tmElements_t now = currentTime;
  drawTime(now);
  drawDate(now);
  drawMetrics();
}

void MinimalMistakesWatchFace::drawHeader() {
  display.fillRect(0, 0, kDisplayWidth, WATCHFACE_HEADER_HEIGHT, GxEPD_BLACK);
  display.setTextColor(GxEPD_WHITE);
  display.setFont(&FreeSansBold12pt7b);
  display.setCursor(WATCHFACE_HORIZONTAL_PADDING, WATCHFACE_HEADER_HEIGHT - 16);
  display.print(F(WATCHFACE_HEADER_TEXT));
  display.setTextColor(GxEPD_BLACK);
  display.drawFastHLine(WATCHFACE_HORIZONTAL_PADDING,
                        WATCHFACE_HEADER_HEIGHT - 10,
                        kDisplayWidth - (WATCHFACE_HORIZONTAL_PADDING * 2),
                        GxEPD_WHITE);
}

void MinimalMistakesWatchFace::drawTime(const tmElements_t& timeInfo) {
  display.setFont(&FreeSansBold24pt7b);

  int hour = timeInfo.Hour;
  bool pm = isPM(hour);
  if (!WATCHFACE_USE_24H) {
    hour = normalized12Hour(hour);
  }

  char buffer[6];
  snprintf(buffer, sizeof(buffer), "%02d:%02d", hour, timeInfo.Minute);
  display.setCursor(WATCHFACE_HORIZONTAL_PADDING, 120);
  display.print(buffer);

  if (!WATCHFACE_USE_24H) {
    display.setFont(&FreeSansBold12pt7b);
    display.setCursor(kDisplayWidth - WATCHFACE_HORIZONTAL_PADDING - 40, 120);
    display.print(pm ? F("PM") : F("AM"));
  }
}

void MinimalMistakesWatchFace::drawDate(const tmElements_t& timeInfo) {
  display.setFont(&FreeSansBold12pt7b);
  const char* weekday = kWeekdays[timeInfo.Wday % 7];
  const char* month = kMonths[(timeInfo.Month - 1) % 12];

  display.setCursor(WATCHFACE_HORIZONTAL_PADDING, 150);
  display.printf("%s  %s %02d", weekday, month, timeInfo.Day);

  display.setCursor(WATCHFACE_HORIZONTAL_PADDING, 174);
  display.printf("%04d", tmYearToCalendar(timeInfo.Year));
}

void MinimalMistakesWatchFace::drawMetrics() {
  display.setFont(&FreeMono9pt7b);

  int16_t yCursor = 192;

#if WATCHFACE_SHOW_BATTERY
  float voltage = getBatteryVoltage();
  display.setCursor(WATCHFACE_HORIZONTAL_PADDING, yCursor);
  display.printf("BAT  %1.2fV", voltage);
  yCursor -= 14;
#endif

#if WATCHFACE_SHOW_STEPS
  uint32_t stepCount = sensor.getCounter();
  display.setCursor(WATCHFACE_HORIZONTAL_PADDING, yCursor);
  display.printf("STP  %lu", static_cast<unsigned long>(stepCount));
  yCursor -= 14;
#endif
}

int MinimalMistakesWatchFace::normalized12Hour(int hour) const {
  hour = hour % 12;
  return hour == 0 ? 12 : hour;
}

bool MinimalMistakesWatchFace::isPM(int hour) const { return hour >= 12; }
