/* 
 * Project : viewvhpic — Lightweight .vhpic Image Viewer
 * Author  : Viktor Glebov / V01G04A81
 * Source  : https://github.com/vigatron/viewvhpic
 * License : MIT
 * Date    : Sep 2025 - May 2026
 */

#include <stdio.h>
#include <stdint.h>

#include <array>
#include <cstdint>
#include <fstream>
#include <iostream>

#include <QWidget>
#include <QApplication>

#include "WidgetPic256.hpp"


int main(int argc, char **argv)
{
    if(argc < 2) {
        printf("no parameter given (.vhpic)\n");
        return 0;
    }

    QApplication app(argc, argv);

    WidgetPic256  wdgMain;

    const char * fname = argv[1];
    if(!wdgMain.loadImage(fname)) {
        printf("Invalid .vhpic format\n");
        return 1;
    }

    wdgMain.show();
    wdgMain.update();

    return app.exec();
}

