#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <QFileDialog>
#include <QMessageBox>
#include <QInputDialog>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    setWindowTitle("RAII Файловый редактор - Лабораторная работа №8");
    resize(800, 600);

    connect(ui->openBtn, &QPushButton::clicked, this, &MainWindow::onOpenFile);
    connect(ui->saveBtn, &QPushButton::clicked, this, &MainWindow::onSaveFile);
    connect(ui->addBtn, &QPushButton::clicked, this, &MainWindow::onAddLine);
    connect(ui->removeBtn, &QPushButton::clicked, this, &MainWindow::onRemoveLine);
    connect(ui->editBtn, &QPushButton::clicked, this, &MainWindow::onEditLine);

    ui->listWidget->setSelectionMode(QAbstractItemView::SingleSelection);
    ui->listWidget->setAlternatingRowColors(true);
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::updateDisplay()
{
    ui->listWidget->clear();
    for (const auto& line : m_data) {
        ui->listWidget->addItem(QString::fromStdString(line));
    }

    if (m_currentFile && m_currentFile->isOpen()) {
        ui->fileInfoLabel->setText("Файл открыт: " + QString::fromStdString(m_currentFileName));
        ui->lineCountLabel->setText(QString::number(m_data.size()));
    } else {
        ui->fileInfoLabel->setText("Файл не открыт");
        ui->lineCountLabel->setText("0");
    }
}

void MainWindow::clearData()
{
    m_data.clear();
    m_currentFile.reset();
    m_currentFileName.clear();
    updateDisplay();
}

void MainWindow::loadFile(const std::string& filename)
{
    try {
        m_currentFile = std::make_unique<FileRaii>(filename, "r+");
        m_currentFileName = filename;

        m_data = m_currentFile->readAllLines();

        updateDisplay();

        QMessageBox::information(this, "Успех",
                                 QString("Файл открыт!\nПуть: %1\nСтрок: %2")
                                     .arg(QString::fromStdString(filename))
                                     .arg(m_data.size()));

    } catch (const std::exception& e) {
        QMessageBox::warning(this, "Ошибка", e.what());
        clearData();
    }
}

void MainWindow::saveFile()
{
    if (m_data.empty() && m_currentFileName.empty()) {
        QMessageBox::warning(this, "Ошибка", "Нет данных для сохранения!");
        return;
    }

    if (m_currentFileName.empty()) {
        onOpenFile();
        if (m_currentFileName.empty()) return;
    }

    try {
        if (!m_currentFile || !m_currentFile->isOpen()) {
            m_currentFile = std::make_unique<FileRaii>(m_currentFileName, "w");
        }

        m_currentFile->writeAllLines(m_data);

        QMessageBox::information(this, "Успех", "Файл сохранён!");

    } catch (const std::exception& e) {
        QMessageBox::warning(this, "Ошибка", e.what());
    }
}

void MainWindow::onOpenFile()
{
    QString filename = QFileDialog::getOpenFileName(this,
                                                    "Открыть файл",
                                                    QString(),
                                                    "Текстовые файлы (*.txt)");

    if (filename.isEmpty()) return;

    loadFile(filename.toStdString());
}

void MainWindow::onSaveFile()
{
    saveFile();
}

void MainWindow::onAddLine()
{
    bool ok;
    QString text = QInputDialog::getText(this, "Добавить строку",
                                         "Введите текст:", QLineEdit::Normal, "", &ok);

    if (ok) {
        m_data.push_back(text.toStdString());
        updateDisplay();
    }
}

void MainWindow::onRemoveLine()
{
    int currentRow = ui->listWidget->currentRow();
    if (currentRow >= 0 && currentRow < (int)m_data.size()) {
        m_data.erase(m_data.begin() + currentRow);
        updateDisplay();
    } else {
        QMessageBox::warning(this, "Ошибка", "Выберите строку для удаления!");
    }
}

void MainWindow::onEditLine()
{
    int currentRow = ui->listWidget->currentRow();
    if (currentRow >= 0 && currentRow < (int)m_data.size()) {
        bool ok;
        QString newText = QInputDialog::getText(this, "Редактировать строку",
                                                "Измените текст:", QLineEdit::Normal,
                                                QString::fromStdString(m_data[currentRow]), &ok);

        if (ok && !newText.isEmpty()) {
            m_data[currentRow] = newText.toStdString();
            updateDisplay();
        }
    } else {
        QMessageBox::warning(this, "Ошибка", "Выберите строку для редактирования!");
    }
}
