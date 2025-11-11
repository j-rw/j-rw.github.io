#pragma once

// Toggle between 24 hour (true) and 12 hour (false) time rendering.
#ifndef WATCHFACE_USE_24H
#define WATCHFACE_USE_24H 1
#endif

// Customize the title that appears in the header band.
#ifndef WATCHFACE_HEADER_TEXT
#define WATCHFACE_HEADER_TEXT "MINIMAL MISTAKES"
#endif

// Set to true to render the pedometer step counter.
#ifndef WATCHFACE_SHOW_STEPS
#define WATCHFACE_SHOW_STEPS 1
#endif

// Set to true to render the current battery voltage.
#ifndef WATCHFACE_SHOW_BATTERY
#define WATCHFACE_SHOW_BATTERY 1
#endif

// Accent band height in pixels.
#ifndef WATCHFACE_HEADER_HEIGHT
#define WATCHFACE_HEADER_HEIGHT 48
#endif

// Horizontal padding applied to all text rows.
#ifndef WATCHFACE_HORIZONTAL_PADDING
#define WATCHFACE_HORIZONTAL_PADDING 16
#endif
