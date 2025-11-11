#include <Arduino.h>

#include "MinimalMistakesWatchFace.h"
#include "config.h"

MinimalMistakesWatchFace watchy(settings);

void setup() { watchy.init(); }

void loop() {}
