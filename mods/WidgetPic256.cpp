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
    FILE *ptr = fopen(fname, "rb");
    if( ptr == NULL) {
        return false; }

    int result1 = fread(& hdr, sizeof(WidgetPic256::sthdr), 1, ptr);        // Read Header

    // Check header
    if(!checkhdr()) {
        return false; }

    // Prepare memory buffer
    const int BUFFER_SZ = hdr.wdth * hdr.hght;
    frameBuffer = new unsigned char[BUFFER_SZ];

    // Read content
    int result2 = fread( getFrameBuffer(), hdr.wdth * hdr.hght, 1, ptr);    // Read Pix Data
    fclose(ptr);

    // Convert picture to QImage
    setBaseSize(hdr.wdth * scale, hdr.hght * scale);
    _image = new QImage(frameBuffer, hdr.wdth, hdr.hght, QImage::Format_Indexed8 );
    setPalette8bvh(_image);

    // Update Widget Title
    originalName = QString(fname);
    QFileInfo info(originalName);
    setWindowTitle( info.baseName() + ".bmp" );

    // Cached image
    convImage = _image->convertToFormat ( QImage::Format_RGB32, Qt::ThresholdDither|Qt::AutoColor);

    update();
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
