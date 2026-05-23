/* 
 * Project : viewvhpic — Lightweight .vhpic Image Viewer
 * Author  : Viktor Glebov / V01G04A81
 * Source  : https://github.com/vigatron/viewvhpic
 * License : MIT
 * Date    : Sep 2025 - May 2026
 */

#include "WidgetPic256.hpp"

#include <QFileInfo>

WidgetPic256::WidgetPic256(QWidget * parent) 
    : QWidget(parent)
{
    hdr.wdth = 0;
    setMinimumSize(128, 128);
}

void WidgetPic256::paintEvent(QPaintEvent *e)
{
    if(!hdr.wdth) return;
    QPainter    p(this);
    bool        flag_resize = true;
    QRect bufrect = QRect(0, 0, hdr.wdth, hdr.hght);
    QRect scrrect = rect();
    p.drawImage(scrrect, convImage, flag_resize ? bufrect : scrrect);
}

bool WidgetPic256::checkhdr()
{
    if(hdr.hdr[0] != 'V') return false;
    if(hdr.hdr[1] != 'H') return false;
    if(hdr.hdr[2] != 'P') return false;
    if(hdr.hdr[3] != 'X') return false;

    if( hdr.wdth > 1024 * 4) return false;
    if( hdr.wdth > 1024 * 4) return false;

    return true;
}

bool WidgetPic256::loadImage(const char * fname)
{
    printf("Reading vhpx from %s\n", fname);

    FILE * pfile = fopen(fname, "rb");
    if( pfile == NULL) { return false; }

    bool loadflag = loadarray(pfile);

    fclose(pfile);

    if(!loadflag) return false;

    // Convert picture to QImage
    setBaseSize(hdr.wdth * scale, hdr.hght * scale);
    _image = new QImage(bindata.data(), hdr.wdth, hdr.hght, QImage::Format_Indexed8 );
    setPalette8bvh(_image);

    // Update Widget Title
    originalName = QString(fname);
    QFileInfo info(originalName);
    setWindowTitle(info.fileName());

    // Cached image
    convImage = _image->convertToFormat ( QImage::Format_RGB32, Qt::ThresholdDither|Qt::AutoColor);

    resize( hdr.wdth * 1, hdr.hght * 1);
    update();
    return true;
}

bool WidgetPic256::loadarray(FILE *pfile) {

    // Read Header
    int result1 = fread(& hdr, sizeof(WidgetPic256::sthdr), 1, pfile);
    if(!result1) { return false; }

    // Check header
    if(!checkhdr()) { return false; }

    // Prepare memory buffer
    const int ALIGNED_W =  (hdr.wdth % 4) ? ((hdr.wdth & ~3) + 4) : hdr.wdth;
    const int BUFFER_SZ = ALIGNED_W * hdr.hght;
    bindata.assign(BUFFER_SZ, 0);

    // Read content lina by line
    for( int line = 0 ; line < hdr.hght; line++) {
        int offset = line * ALIGNED_W;
        int result2 = fread( getFrameBuffer() + offset, hdr.wdth, 1, pfile);
        if(!result2) return false;
    }

    return true;
}

void WidgetPic256::keyPressEvent(QKeyEvent *event)
{
    if (event->key() == Qt::Key_Plus) {
        resize( hdr.wdth * 2, hdr.hght * 2);
        update();
    } else if (event->key() == Qt::Key_Minus) {
        resize( hdr.wdth * 1, hdr.hght * 1);
        update();
    } else if (event->key() == Qt::Key_F2 ) {
        QFileInfo info(originalName);
        _image->save( info.completeBaseName() + ".bmp");
    } else {
        // стандартная обработка
        QWidget::keyPressEvent(event);
    }
}

// Generate 8-bit palette        
void WidgetPic256::setPalette8bvh(QImage * _image) {
    QVector<QRgb> colors;
    for(int i=0;i<256;i++) { colors.push_back(CLR32(i)); }
    _image->setColorCount(256);
    _image->setColorTable(colors);
}
