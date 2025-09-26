#include "grapcat.h"

GrapCat::GrapCat(QObject *parent)
    : QObject{parent}
{}

void GrapCat::initialFunc()
{
    colorizer colorize;
    align aling_to(RS2_STREAM_COLOR);

    pipeline pipe;
    pipe.start();


}
