#pragma once

struct clippingWindow {
    int xmin = 0;
    int ymin = 0;
    int xmax = 0;
    int ymax = 0;
};

struct clippedLine {
    bool visible = false;
    int x1 = 0;
    int y1 = 0;
    int x2 = 0;
    int y2 = 0;
};
