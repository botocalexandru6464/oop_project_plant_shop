#pragma once

#include <QtWidgets/QMainWindow>
#include "ui_oop_project_plant_shop.h"

class oop_project_plant_shop : public QMainWindow
{
    Q_OBJECT

public:
    oop_project_plant_shop(QWidget *parent = nullptr);
    ~oop_project_plant_shop();

private:
    Ui::oop_project_plant_shopClass ui;
};

