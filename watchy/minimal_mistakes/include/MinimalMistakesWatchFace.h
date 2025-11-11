#pragma once

#include <Watchy.h>

#include "watchface_config.h"

class MinimalMistakesWatchFace : public Watchy {
 public:
  explicit MinimalMistakesWatchFace(const watchySettings& settings);

  void drawWatchFace() override;

 private:
  void drawHeader();
  void drawTime(const tmElements_t& timeInfo);
  void drawDate(const tmElements_t& timeInfo);
  void drawMetrics();

  int normalized12Hour(int hour) const;
  bool isPM(int hour) const;
};*** End Patch
