#include <QApplication>
#include <QFont>
#include <QLocale>
#include "mainwindow.h"

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);
    
    // 设置应用程序信息
    app.setApplicationName("Gomoku");
    app.setApplicationVersion("1.0.0");
    app.setOrganizationName("GomokuGame");
    
    // 设置默认字体
    QFont defaultFont = app.font();
    defaultFont.setPointSize(10);
    app.setFont(defaultFont);
    
    // 设置全局样式
    app.setStyleSheet(R"(
        QToolTip {
            background-color: #2c3e50;
            color: white;
            border: none;
            padding: 4px 8px;
            border-radius: 4px;
        }
        
        QMessageBox {
            background-color: #f8f9fa;
        }
        
        QMessageBox QLabel {
            color: #2c3e50;
            font-size: 13px;
        }
        
        QMessageBox QPushButton {
            min-width: 80px;
            padding: 6px 16px;
            background-color: #4CAF50;
            color: white;
            border: none;
            border-radius: 4px;
        }
        
        QMessageBox QPushButton:hover {
            background-color: #45a049;
        }
    )");
    
    // 创建并显示主窗口
    Gomoku::MainWindow mainWindow;
    mainWindow.show();
    
    return app.exec();
}
