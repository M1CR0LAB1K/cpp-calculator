#pragma once

#include "calculator.h"

#include <QMainWindow>
#include <QString>

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    MainWindow(QWidget* parent = nullptr);
    ~MainWindow();

private slots:
    void on_pbt_zero_clicked();
    void on_pbt_one_clicked();
    void on_pbt_two_clicked();
    void on_pbt_three_clicked();
    void on_pbt_four_clicked();
    void on_pbt_five_clicked();
    void on_pbt_six_clicked();
    void on_pbt_seven_clicked();
    void on_pbt_eight_clicked();
    void on_pbt_nine_clicked();

    void on_pbt_point_clicked();
    void on_pbt_delete_clicked();
    void on_pbt_toggle_sign_clicked();

    void on_pbt_add_clicked();
    void on_pbt_subtract_clicked();
    void on_pbt_multiply_clicked();
    void on_pbt_divide_clicked();
    void on_pbt_power_clicked();
    void on_pbt_equals_clicked();
    void on_pbt_clear_clicked();

    void on_pbt_memory_save_clicked();
    void on_pbt_memory_recall_clicked();
    void on_pbt_memory_clear_clicked();

private:
    enum class Operation {
        NO_OPERATION,
        ADDITION,
        SUBTRACTION,
        MULTIPLICATION,
        DIVISION,
        POWER
    };

    static QString OpToString(Operation operation);
    void AddText(const QString& suffix);
    void SetText(const QString& text);
    void SetOperation(Operation operation);
    void ShowResult(Number number);

    Ui::MainWindow* ui_;
    Calculator calculator_;
    QString input_number_;
    Number active_number_ = 0;
    Operation current_operation_ = Operation::NO_OPERATION;
    Number memory_number_ = 0;
    bool has_memory_ = false;
};
