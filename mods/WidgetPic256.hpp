/* 
 * Project : viewvhpic — Lightweight .vhpic Image Viewer
 * Author  : Viktor Glebov / V01G04A81
 * Source  : https://github.com/vigatron/viewvhpic
 * License : MIT
 * Date    : Sep 2025 - May 2026
 */

#pragma once

#include <QPixmap>
#include <QPainter>
#include <QWidget>
#include <QMouseEvent>

#include "colors.hpp"


class WidgetPic256 : public QWidget
{
    public:

        struct sthdr {
            uint8_t     hdr[4];
            uint16_t    wdth;
            uint16_t    hght; } __attribute__((packed));

        explicit WidgetPic256(QWidget * parent = nullptr); 

        void        setPixel(int x, int y, uint8_t c)   { int offs = y*hdr.wdth + x; frameBuffer[offs] = c; }
        uint8_t     getPixel(int x, int y)              { int offs = y*hdr.wdth + x; return frameBuffer[offs]; }

        unsigned char   *   getFrameBuffer()        { return frameBuffer; }
        QImage          *   getImage()              { return _image; }
        int                 getw()                  { return hdr.wdth; }
        int                 geth()                  { return hdr.hght; }
        void                fill( uint8_t color)    { memset(frameBuffer, color, hdr.wdth * hdr.hght); }

        bool loadImage(const char * fname);

    protected:

        void paintEvent(QPaintEvent *e) override;
        void keyPressEvent(QKeyEvent *event) override;

    private:

        bool checkhdr();

        void setPalette8bvh(QImage * _image) {
            // Generate 8-bit palette
            QVector<QRgb> colors;
            for(int i=0;i<256;i++) { colors.push_back(CLR32(i)); }
            _image->setColorCount(256);
            _image->setColorTable(colors);
        }

        unsigned char *frameBuffer;
        QImage *_image;
        QImage convImage;
        int scale=1;

        QString originalName;
        sthdr hdr;
};


#ifdef COMMENTED_CODE

// #define PACKED_STRUCT __attribute__((packed))

// Generate .cells file
void GenCells() {

    const int W=8,H=8;

    int start_cell_x = 41;
    int start_cell_y = 93;

    // int start_cell_x = 14;
    // int start_cell_y = 3;

    int offs_startx = start_cell_x * W;
    int offs_starty = start_cell_y * H;

    // Output
    std::array<uint8_t, 16 * 1024> arr{};


    for(uint8_t cellj=0; cellj < 8; cellj++) {
        for(uint8_t celli=0; celli<32; celli++) {

            int celln = cellj*32 + celli;
            
            for(uint8_t j=0;j<8;j++) {
                for(uint8_t i=0;i<8;i++) {

                    int offs_pix_x = celli*W + i;
                    int offs_pix_y = cellj*H + j;
                    int pixx = offs_startx + offs_pix_x;
                    int pixy = offs_starty + offs_pix_y;
                    uint8_t color = wdgpic.getPixel( pixx, pixy);

                    // c256
                    int offs = (j*2048) + (celln*8) + i;
                    arr[offs] = color;
                }
            }
        }
    }

    // Save results
    std::ofstream ofs("output.cells", std::ios::binary);
    if (!ofs) {
        std::cerr << "Cant create file\n";
        return; }

    ofs.write(reinterpret_cast<const char*>(arr.data()), arr.size());
    ofs.close();
}

#endif
