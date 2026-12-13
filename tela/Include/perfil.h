#ifndef PERFIL_H
#define PERFIL_H

#include <QMainWindow>

class Perfil : public QMainWindow
{
    Q_OBJECT

public:
    explicit Perfil(QWidget *parent = nullptr);
    ~Perfil() override = default;

private:
    Perfil(const Perfil&) = delete;
    Perfil& operator=(const Perfil&) = delete;
};

#endif
