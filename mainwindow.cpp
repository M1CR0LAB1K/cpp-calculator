#include "mainwindow.h"
#include "ui_mainwindow.h"

namespace {

QString NormalizeNumber(const QString& text) {
    if (text.isEmpty()) {
        return "0";
    }
    if (text.startsWith('-')) {
        const QString number = NormalizeNumber(text.mid(1));
        return number == "0" ? number : "-" + number;
    }
    if (text.startsWith('.')) {
        return "0" + text;
    }

    QString number = text;
    while (number.size() > 1 && number.startsWith('0') && !number.startsWith("0.")) {
        number = number.mid(1);
    }
    return number;
}

}  // namespace

MainWindow::MainWindow(QWidget* parent)
    : QMainWindow(parent), ui_(new Ui::MainWindow) {
    ui_->setupUi(this);
    SetText("0");
    ui_->l_memory->setText("");
    ui_->l_formula->setText("");
}

MainWindow::~MainWindow() {
    delete ui_;
}

void MainWindow::AddText(const QString& suffix) {
    if (current_operation_ == Operation::NO_OPERATION) {
        ui_->l_formula->clear();
    }
    SetText(input_number_ + suffix);
}

void MainWindow::SetText(const QString& text) {
    input_number_ = NormalizeNumber(text);
    active_number_ = input_number_.toDouble();
    ui_->l_result->setText(input_number_);
}

void MainWindow::on_pbt_seven_clicked() {
    AddText("7");
}

void MainWindow::on_pbt_eight_clicked() {
    AddText("8");
}

void MainWindow::on_pbt_nine_clicked() {
    AddText("9");
}

void MainWindow::on_pbt_four_clicked() {
    AddText("4");
}

void MainWindow::on_pbt_five_clicked() {
    AddText("5");
}

void MainWindow::on_pbt_six_clicked() {
    AddText("6");
}

void MainWindow::on_pbt_one_clicked() {
    AddText("1");
}

void MainWindow::on_pbt_two_clicked() {
    AddText("2");
}

void MainWindow::on_pbt_three_clicked() {
    AddText("3");
}

void MainWindow::on_pbt_point_clicked() {
    if (!input_number_.contains('.')) {
        AddText(".");
    }
}

void MainWindow::on_pbt_zero_clicked() {
    AddText("0");
}

void MainWindow::on_pbt_delete_clicked() {
    if (input_number_.isEmpty()) {
        return;
    }

    QString shortened_text = input_number_;
    shortened_text.chop(1);
    SetText(shortened_text);
}

void MainWindow::on_pbt_toggle_sign_clicked() {
    if (input_number_.isEmpty()) {
        return;
    }

    if (input_number_.startsWith('-')) {
        SetText(input_number_.mid(1));
    } else {
        SetText("-" + input_number_);
    }
}

QString MainWindow::OpToString(Operation operation) {
    switch (operation) {
    case Operation::NO_OPERATION:
        return {};
    case Operation::ADDITION:
        return "+";
    case Operation::SUBTRACTION:
        return "−";
    case Operation::MULTIPLICATION:
        return "×";
    case Operation::DIVISION:
        return "÷";
    case Operation::POWER:
        return "^";
    }
    return {};
}

void MainWindow::SetOperation(Operation operation) {
    if (current_operation_ == Operation::NO_OPERATION) {
        calculator_.Set(active_number_);
        input_number_.clear();
    }
    current_operation_ = operation;
    ui_->l_formula->setText(QString("%1 %2")
                               .arg(calculator_.GetNumber())
                               .arg(OpToString(current_operation_)));
}

void MainWindow::ShowResult(Number number) {
    active_number_ = number;
    ui_->l_result->setText(QString::number(active_number_));
    input_number_.clear();
}

void MainWindow::on_pbt_add_clicked() {
    SetOperation(Operation::ADDITION);
}

void MainWindow::on_pbt_subtract_clicked() {
    SetOperation(Operation::SUBTRACTION);
}

void MainWindow::on_pbt_multiply_clicked() {
    SetOperation(Operation::MULTIPLICATION);
}

void MainWindow::on_pbt_divide_clicked() {
    SetOperation(Operation::DIVISION);
}

void MainWindow::on_pbt_power_clicked() {
    SetOperation(Operation::POWER);
}

void MainWindow::on_pbt_equals_clicked() {
    if (current_operation_ == Operation::NO_OPERATION) {
        return;
    }

    ui_->l_formula->setText(QString("%1 %2 %3 =")
                               .arg(calculator_.GetNumber())
                               .arg(OpToString(current_operation_))
                               .arg(active_number_));

    switch (current_operation_) {
    case Operation::NO_OPERATION:
        return;
    case Operation::ADDITION:
        calculator_.Add(active_number_);
        break;
    case Operation::SUBTRACTION:
        calculator_.Sub(active_number_);
        break;
    case Operation::MULTIPLICATION:
        calculator_.Mul(active_number_);
        break;
    case Operation::DIVISION:
        calculator_.Div(active_number_);
        break;
    case Operation::POWER:
        calculator_.Pow(active_number_);
        break;
    }

    ShowResult(calculator_.GetNumber());
    current_operation_ = Operation::NO_OPERATION;
}

void MainWindow::on_pbt_clear_clicked() {
    current_operation_ = Operation::NO_OPERATION;
    ui_->l_formula->clear();
    SetText("0");
}

void MainWindow::on_pbt_memory_save_clicked() {
    memory_number_ = active_number_;
    has_memory_ = true;
    ui_->l_memory->setText("M");
}

void MainWindow::on_pbt_memory_recall_clicked() {
    if (has_memory_) {
        if (current_operation_ == Operation::NO_OPERATION) {
            ui_->l_formula->clear();
        }
        ShowResult(memory_number_);
    }
}

void MainWindow::on_pbt_memory_clear_clicked() {
    has_memory_ = false;
    ui_->l_memory->clear();
}
