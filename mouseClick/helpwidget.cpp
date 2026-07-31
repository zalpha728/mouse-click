#include "helpwidget.h"
#include "ui_helpwidget.h"

HelpWidget::HelpWidget(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::HelpWidget)
{

    this -> setFixedSize(250, 250);
    this->setWindowFlags(Qt::Window);
    ui->setupUi(this);
}

HelpWidget::~HelpWidget()
{
    delete ui;
}
