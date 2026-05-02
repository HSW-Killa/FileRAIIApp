#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <memory>
#include <vector>
#include <string>
#include "FileRaii.h"

QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void onOpenFile();
    void onSaveFile();
    void onAddLine();
    void onRemoveLine();
    void onEditLine();

private:
    Ui::MainWindow *ui;
    std::unique_ptr<FileRaii> m_currentFile;
    std::vector<std::string> m_data;
    std::string m_currentFileName;

    void updateDisplay();
    void clearData();
    void loadFile(const std::string& filename);
    void saveFile();
};

#endif // MAINWINDOW_H
