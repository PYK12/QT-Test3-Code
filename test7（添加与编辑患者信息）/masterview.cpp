#include "masterview.h"
#include "ui_masterview.h"
#include <QDebug>
#include "idatabase.h"

#include "loginview.h"
#include "welcomeview.h"
#include "doctorview.h"
#include "patientview.h"
#include "departmentview.h"
#include "patienteditview.h"

MasterView::MasterView(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::MasterView)
{
    ui->setupUi(this);

    this->setWindowFlag(Qt::FramelessWindowHint);


    goLoginView();

    IDatabase::getInstance();

}

MasterView::~MasterView()
{
    delete ui;
}

void MasterView::goLoginView()
{
    qDebug() << "goLoginView";
    if (loginView == nullptr) {
        loginView = new LoginView(this);
        connect(loginView, &LoginView::loginSuccess, this, &MasterView::goWelcomeView);
    }
    pushWidgetToStackView(loginView);
}

void MasterView::goWelcomeView()
{
    qDebug() << "goWelcomeView";
    if (welcomeView == nullptr) {
        welcomeView = new WelcomeView(this);
    }
    pushWidgetToStackView(welcomeView);

    connect(welcomeView,SIGNAL(goDoctorView()),this,SLOT(goDoctorView()));
    connect(welcomeView,SIGNAL(goPatientView()),this,SLOT(goPatientView()));
    connect(welcomeView,SIGNAL(goDepartmentView()),this,SLOT(goDepartmentView()));
}

void MasterView::goDoctorView()
{
    qDebug() << "goDoctorView";
    if (doctorView == nullptr) {
        doctorView = new DoctorView(this);
    }
    pushWidgetToStackView(doctorView);
}

void MasterView::goPatientView()
{
    qDebug() << "goPatientView";
    if (patientView == nullptr) {
        patientView = new PatientView(this);
        connect(patientView,SIGNAL(goPatientEditView(int)),this,SLOT(goPatientEditView(int)));
    }
    pushWidgetToStackView(patientView);

}

void MasterView::goDepartmentView()
{
    qDebug() << "goDepartmentView";
    if (departmentView == nullptr) {
        departmentView = new DepartmentView(this);
    }
    pushWidgetToStackView(departmentView);
}

void MasterView::goPatientEditView(int rowNo)
{
    qDebug() << "goPatientEditView";
    if (patientEditView == nullptr) {
        patientEditView = new PatientEditView(this,rowNo);
    }
    pushWidgetToStackView(patientEditView);

    connect(patientEditView,SIGNAL(goPreviousView()),this,SLOT(goPreviousView()));
}

void MasterView::goPreviousView()
{
    int count = ui->stackedWidget->count();
    if (count > 1) {
        ui->stackedWidget->setCurrentIndex(count - 2);
        ui->labelTitle->setText(ui->stackedWidget->currentWidget()->windowTitle());

        QWidget *widget = ui->stackedWidget->widget(count - 1);
        ui->stackedWidget->removeWidget(widget);

        if (widget == welcomeView) {
                    welcomeView = nullptr;
                    delete widget;
                }
                else if (widget == doctorView) {
                    doctorView = nullptr;
                    delete widget;
                }
                else if (widget == patientView) {
                    patientView = nullptr;
                    delete widget;
                }
        else if (widget == patientEditView) {
            patientEditView = nullptr;
            delete widget;
        }
        else if (widget == departmentView) {
            departmentView = nullptr;
            delete widget;
        }
    }
}

void MasterView::pushWidgetToStackView(QWidget *widget)
{
    if (ui->stackedWidget->indexOf(widget) == -1) {
        ui->stackedWidget->addWidget(widget);
    }

    int count = ui->stackedWidget->count();
    ui->stackedWidget->setCurrentIndex(count - 1);
    ui->labelTitle->setText(widget->windowTitle());
}

void MasterView::on_btBack_clicked()
{
    goPreviousView();
}


void MasterView::on_stackedWidget_currentChanged(int arg1)
{
    int count = ui->stackedWidget->count();
    if(count > 1)
        ui->btBack->setEnabled(true);
    else
        ui->btBack->setEnabled(false);

    QString title = ui->stackedWidget->currentWidget()->windowTitle();

    if(title == "欢迎"){
        ui->btLogout->setEnabled(true);
        ui->btBack->setEnabled(false);

    }else
        ui->btLogout->setEnabled(false);


}


void MasterView::on_btLogout_clicked()
{
    goPreviousView();
}

