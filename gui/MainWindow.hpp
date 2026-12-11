#pragma once
#include <QMainWindow>
#include <memory>
#include "../core/BioSecDhcpEngine.hpp"
class QLabel;
class QPushButton;
class QTimer;
class QTableWidget;
class QListWidget;
class QComboBox;
class QLineEdit;
class QProgressBar;
class MainWindow : public QMainWindow
{
public:
    explicit MainWindow(QWidget *parent = nullptr);

private:
    void refresh();
    void sendPacket();
    void runScenario();
    void runAll();
    void resetEngine();

private:
    std::unique_ptr<biosec::BioSecDhcpEngine> engine_;
    QLabel *processed_;
    QLabel *blocked_;
    QLabel *pool_;
    QLabel *health_;
    QTableWidget *leases_;
    QTableWidget *devices_;
    QListWidget *log_;
    QComboBox *message_;
    QComboBox *scenario_;
    QLineEdit *mac_;
    QProgressBar *usage_;
    QPushButton *demoControl_;
    QTimer *demoTimer_;
    unsigned demoStep_ = 0;
};
