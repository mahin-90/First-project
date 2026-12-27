#ifndef THEME_H
#define THEME_H

inline const char *darkTheme = R"(
    QWidget { background: #121420; color: #e6e8f0; font-size: 14px; }
    QLabel { background: transparent; }
    QFrame#card { background: #1d2033; border-radius: 12px; }
    QLabel#title { font-size: 24px; font-weight: bold; }
    QLabel#muted { color: #8b90a8; }
    QLabel#big { font-size: 32px; font-weight: bold; color: #7aa2f7; }
    QLabel#section { font-size: 16px; font-weight: bold; }
    QLineEdit { background: #1d2033; border: 1px solid #343954;
                border-radius: 6px; padding: 6px; }
    QLineEdit:focus { border-color: #7aa2f7; }
    QPushButton { background: #7aa2f7; color: #121420; border: none;
                  border-radius: 6px; padding: 8px 18px; font-weight: bold; }
    QPushButton:hover { background: #9ab8fa; }
    QTableWidget { background: #1d2033; border: none; border-radius: 8px;
                   gridline-color: #2b2f47; }
    QHeaderView::section { background: #262a41; border: none;
                           padding: 6px; font-weight: bold; }
    QTabWidget::pane { border: 1px solid #343954; }
    QTabBar::tab { padding: 8px 20px; background: #1d2033; }
    QTabBar::tab:selected { background: #343954; }
    QComboBox { background: #1d2033; border: 1px solid #343954;
            border-radius: 6px; padding: 6px; }
)";

#endif