#ifndef IMAGEREPOSITORY_H
#define IMAGEREPOSITORY_H

#include <QMap>
#include <QPixmap>
#include <QString>
#include <QDebug>

class ImageRepository {
public:
    static QPixmap& getImage(const QString& path) {
        static QMap<QString, QPixmap> images;
        if (!images.contains(path)) {
            QPixmap img;
            if (!img.load(path)) {
                qDebug() << "Failed to load image:" << path;
            }
            images[path] = img;
        }
        return images[path];
    }
};


#endif // IMAGEREPOSITORY_H
