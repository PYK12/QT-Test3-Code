#ifndef MASTERVIEW_H
#define MASTERVIEW_H

#include <QWidget>
class LoginView;
class WelcomeView;
class DoctorView;
class PatientView;
class DepartmentView;
class PatientEditView;

namespace Ui {
class MasterView;
}

class MasterView : public QWidget
{
    Q_OBJECT

public:
    explicit MasterView(QWidget *parent = nullptr);
    ~MasterView();

private slots:
    void goLoginView();
    void goWelcomeView();
    void goDoctorView();
    void goPatientView();
    void goDepartmentView();
    void goPatientEditView(int rowNo);
    void goPreviousView();

    void on_btBack_clicked();

    void on_stackedWidget_currentChanged(int arg1);

    void on_btLogout_clicked();

private:
    void pushWidgetToStackView(QWidget *widget);

    Ui::MasterView *ui;

    LoginView *loginView = nullptr;
    WelcomeView *welcomeView = nullptr;
    DoctorView *doctorView = nullptr;
    PatientView *patientView = nullptr;
    DepartmentView *departmentView = nullptr;
    PatientEditView *patientEditView = nullptr;
};

#endif // MASTERVIEW_H
