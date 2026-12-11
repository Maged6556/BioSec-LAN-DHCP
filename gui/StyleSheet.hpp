#pragma once
namespace BioSecStyle
{
    inline constexpr const char *qss = R"QSS(
QWidget{background:#0b1020;color:#dbe7f5;font-family:'Segoe UI',sans-serif;font-size:10pt} QMainWindow{background:#0b1020} QFrame#card{background:#121a2b;border:1px solid #26344a;border-radius:10px} QLabel#title{font-size:22pt;font-weight:700;color:#f4f8ff} QLabel#muted{color:#8da2bd} QLabel#metric{font-size:24pt;font-weight:700;color:#56e0c2} QPushButton{background:#18263b;border:1px solid #30445e;border-radius:6px;padding:8px 13px;color:#e4efff} QPushButton:hover{background:#203651;border-color:#56e0c2} QPushButton#primary{background:#087e78;border-color:#13a89b;font-weight:700} QLineEdit,QComboBox{background:#0e1727;border:1px solid #30445e;border-radius:5px;padding:7px;color:#e4efff} QTableWidget,QListWidget{background:#0e1727;alternate-background-color:#131f31;gridline-color:#26344a;border:1px solid #26344a;border-radius:6px} QHeaderView::section{background:#18263b;color:#a9bdd6;border:0;padding:7px;font-weight:600} QTabWidget::pane{border:1px solid #26344a;border-radius:6px} QTabBar::tab{background:#121a2b;padding:9px 15px;color:#91a6c0} QTabBar::tab:selected{color:#56e0c2;border-bottom:2px solid #56e0c2} QProgressBar{background:#0e1727;border:0;border-radius:4px;text-align:center;height:12px;color:#dbe7f5} QProgressBar::chunk{background:#13b89f;border-radius:4px}
)QSS";
}
