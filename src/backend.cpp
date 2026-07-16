#include "backend.h"
#include <QFile>
#include <QTextStream>
#include <QDir>
#include <QCoreApplication>
#include <QRegularExpression>
#include <QJsonDocument>
#include <QJsonArray>
#include <QJsonObject>
#include <QStandardPaths>

Backend::Backend(QObject *parent) : QObject(parent) {
    refreshPorts();
    m_currentProjectDir = "/home/pu/sketches";
}

void Backend::appendOutput(const QString &text) {
    m_output += text;
    emit outputChanged();
}

void Backend::setBusy(bool b) {
    m_busy = b;
    emit busyChanged();
}

void Backend::setCurrentProjectDir(const QString &dir) {
    if (m_currentProjectDir != dir) {
        m_currentProjectDir = dir;
        emit currentProjectDirChanged();
    }
}

void Backend::ensureSketchDir(const QString &path) {
    QDir dir(path);
    if (!dir.exists()) {
        if (dir.mkpath(".")) {
            appendOutput("\n[OK] Created: " + path + "\n");
        } else {
            appendOutput("\n[ERROR] Failed: " + path + "\n");
        }
    }
}

void Backend::saveSketch(const QString &path, const QString &code) {
    QDir dir;
    QString dirPath = QFileInfo(path).absolutePath();
    if (!dir.exists(dirPath)) {
        if (!dir.mkpath(dirPath)) {
            appendOutput("\n[ERROR] Cannot create dir: " + dirPath + "\n");
            return;
        }
    }
    
    QFile f(path);
    if (f.open(QIODevice::WriteOnly | QIODevice::Text)) {
        QTextStream stream(&f);
        stream << code;
        stream.flush();
        f.close();
        appendOutput("\n[OK] Saved: " + path + "\n");
        emit fileSaved(path);
    } else {
        appendOutput("\n[ERROR] Cannot save: " + path + "\n");
    }
}

QString Backend::loadSketch(const QString &path) {
    QFile f(path);
    if (!f.open(QIODevice::ReadOnly | QIODevice::Text)) return QString();
    return QTextStream(&f).readAll();
}

void Backend::createNewFile(const QString &dirPath, const QString &fileName, const QString &templateCode) {
    QString fullPath = dirPath + "/" + fileName;
    
    if (QFile::exists(fullPath)) {
        appendOutput("\n[WARNING] Already exists: " + fileName + "\n");
        return;
    }
    
    QDir dir;
    if (!dir.exists(dirPath)) {
        dir.mkpath(".");
    }
    
    saveSketch(fullPath, templateCode);
}

void Backend::createInoFile(const QString &dirPath) {
    QString folderName = QFileInfo(dirPath).fileName();
    QString fileName = folderName + ".ino";
    QString fullPath = dirPath + "/" + fileName;
    
    QDir dir(dirPath);
    QStringList inoFiles = dir.entryList(QStringList() << "*.ino", QDir::Files);
    for (const QString &file : inoFiles) {
        if (file != fileName) {
            QFile::remove(dirPath + "/" + file);
            appendOutput("\n[INFO] Removed: " + file + "\n");
        }
    }
    
    if (QFile::exists(fullPath)) {
        appendOutput("\n[OK] Already exists: " + fileName + "\n");
        return;
    }
    
    QString templateCode = 
        "void setup() {\n"
        "  Serial.begin(9600);\n"
        "  pinMode(LED_BUILTIN, OUTPUT);\n"
        "}\n\n"
        "void loop() {\n"
        "  digitalWrite(LED_BUILTIN, HIGH);\n"
        "  delay(500);\n"
        "  digitalWrite(LED_BUILTIN, LOW);\n"
        "  delay(500);\n"
        "}\n";
    
    saveSketch(fullPath, templateCode);
}

void Backend::createHFile(const QString &dirPath) {
    QString templateCode = 
        "#ifndef MY_LIBRARY_H\n"
        "#define MY_LIBRARY_H\n\n"
        "#include <Arduino.h>\n\n"
        "class MyLibrary {\n"
        "public:\n"
        "  MyLibrary();\n"
        "  void begin();\n"
        "  void doSomething();\n"
        "private:\n"
        "  int _pin;\n"
        "};\n\n"
        "#endif\n";
    createNewFile(dirPath, "MyLibrary.h", templateCode);
}

void Backend::createCppFile(const QString &dirPath) {
    QString templateCode = 
        "#include \"MyLibrary.h\"\n\n"
        "MyLibrary::MyLibrary() {\n"
        "  _pin = LED_BUILTIN;\n"
        "}\n\n"
        "void MyLibrary::begin() {\n"
        "  pinMode(_pin, OUTPUT);\n"
        "}\n\n"
        "void MyLibrary::doSomething() {\n"
        "  digitalWrite(_pin, HIGH);\n"
        "  delay(500);\n"
        "  digitalWrite(_pin, LOW);\n"
        "  delay(500);\n"
        "}\n";
    createNewFile(dirPath, "MyLibrary.cpp", templateCode);
}

void Backend::createNewProject(const QString &dirPath) {
    QDir dir;
    if (!dir.exists(dirPath)) {
        dir.mkpath(dirPath);
        appendOutput("\n[OK] Created project: " + dirPath + "\n");
    }
    
    // Создаем .ino файл с Blink
    QString folderName = QFileInfo(dirPath).fileName();
    QString inoPath = dirPath + "/" + folderName + ".ino";
    
    QString blinkCode = 
        "void setup() {\n"
        "  Serial.begin(9600);\n"
        "  pinMode(LED_BUILTIN, OUTPUT);\n"
        "}\n\n"
        "void loop() {\n"
        "  digitalWrite(LED_BUILTIN, HIGH);\n"
        "  delay(500);\n"
        "  digitalWrite(LED_BUILTIN, LOW);\n"
        "  delay(500);\n"
        "}\n";
    
    saveSketch(inoPath, blinkCode);
    setCurrentProjectDir(dirPath);
    appendOutput("\n[OK] New project created with Blink example\n");
}

void Backend::openProject(const QString &dirPath) {
    if (QDir(dirPath).exists()) {
        setCurrentProjectDir(dirPath);
        appendOutput("\n[OK] Opened project: " + dirPath + "\n");
    } else {
        appendOutput("\n[ERROR] Project not found: " + dirPath + "\n");
    }
}

QStringList Backend::getProjectFiles(const QString &dirPath) {
    QDir dir(dirPath);
    QStringList filters;
    filters << "*.ino" << "*.cpp" << "*.c" << "*.h" << "*.hpp";
    return dir.entryList(filters, QDir::Files);
}

void Backend::exportBinary(const QString &sketchDir) {
    appendOutput("\n[INFO] Exporting binary...\n");
    
    // Создаем папку bin
    QString binDir = sketchDir + "/bin";
    QDir dir;
    if (!dir.exists(binDir)) {
        dir.mkpath(binDir);
    }
    
    // Ищем скомпилированный .hex файл
    QProcess proc;
    proc.start("arduino-cli", {"compile", "--fqbn", "arduino:avr:uno", "--export-binaries", sketchDir});
    proc.waitForFinished(30000);
    
    QString output = QString::fromUtf8(proc.readAllStandardOutput());
    appendOutput(output);
    
    // Ищем .hex файл во временной папке
    QDir tempDir("/tmp");
    QStringList hexFiles = tempDir.entryList(QStringList() << "*.hex", QDir::Files);
    
    if (!hexFiles.isEmpty()) {
        QString latestHex = hexFiles.last();
        QString destFile = binDir + "/" + latestHex;
        QFile::copy("/tmp/" + latestHex, destFile);
        appendOutput("\n[OK] Binary exported to: " + destFile + "\n");
    } else {
        appendOutput("\n[ERROR] No binary found\n");
    }
}

void Backend::searchLibrary(const QString &name) {
    appendOutput("\n[INFO] Searching library: " + name + "\n");
    
    QProcess proc;
    proc.start("arduino-cli", {"lib", "search", name, "--format", "json"});
    proc.waitForFinished(5000);
    
    QString output = QString::fromUtf8(proc.readAllStandardOutput());
    m_searchResults.clear();
    
    QJsonDocument doc = QJsonDocument::fromJson(output.toUtf8());
    if (!doc.isNull()) {
        QJsonArray libs = doc.array();
        for (const QJsonValue &val : libs) {
            QJsonObject obj = val.toObject();
            QString libName = obj["name"].toString();
            QString desc = obj["description"].toString();
            m_searchResults << libName + " - " + desc;
        }
    }
    
    emit searchResultsChanged();
    appendOutput("\n[OK] Found " + QString::number(m_searchResults.size()) + " libraries\n");
}

void Backend::runCli(const QStringList &args, const QString &jobName) {
    setBusy(true);
    appendOutput("\n$ arduino-cli " + args.join(' ') + "\n");

    auto *proc = new QProcess(this);
    proc->setProgram("arduino-cli");
    proc->setArguments(args);
    proc->setProcessChannelMode(QProcess::MergedChannels);

    connect(proc, &QProcess::readyReadStandardOutput, this, [this, proc]() {
        appendOutput(QString::fromUtf8(proc->readAllStandardOutput()));
    });

    connect(proc, QOverload<int, QProcess::ExitStatus>::of(&QProcess::finished),
            this, [this, proc, jobName](int code, QProcess::ExitStatus) {
        bool ok = (code == 0);
        appendOutput(ok ? ("\n[OK] " + jobName + "\n") : ("\n[FAILED] " + jobName + "\n"));
        setBusy(false);
        emit jobFinished(ok, jobName);
        proc->deleteLater();
    });

    proc->start();
}

void Backend::refreshPorts() {
    auto *proc = new QProcess(this);
    proc->start("arduino-cli", {"board", "list"});
    proc->waitForFinished(4000);
    QString out = QString::fromUtf8(proc->readAllStandardOutput());
    proc->deleteLater();

    QStringList found;
    static const QRegularExpression rx("^(/dev/\\S+)");
    for (const QString &line : out.split('\n')) {
        auto m = rx.match(line);
        if (m.hasMatch()) found << m.captured(1);
    }
    m_ports = found;
    emit portsChanged();
}

void Backend::compile(const QString &sketchDir, const QString &fqbn) {
    QString folderName = QFileInfo(sketchDir).fileName();
    QString inoFile = sketchDir + "/" + folderName + ".ino";
    
    if (!QFile::exists(inoFile)) {
        appendOutput("\n[ERROR] No .ino file! Click .ino button first.\n");
        emit jobFinished(false, "Compile");
        return;
    }
    
    appendOutput("\n[INFO] Compiling: " + sketchDir + "\n");
    runCli({"compile", "--fqbn", fqbn, sketchDir}, "Compile");
}

void Backend::upload(const QString &sketchDir, const QString &fqbn, const QString &port) {
    QString folderName = QFileInfo(sketchDir).fileName();
    QString inoFile = sketchDir + "/" + folderName + ".ino";
    
    if (!QFile::exists(inoFile)) {
        appendOutput("\n[ERROR] No .ino file! Click .ino button first.\n");
        emit jobFinished(false, "Upload");
        return;
    }
    
    appendOutput("\n[INFO] Uploading: " + sketchDir + "\n");
    runCli({"upload", "-p", port, "--fqbn", fqbn, sketchDir}, "Upload");
}

void Backend::installLibrary(const QString &name) {
    runCli({"lib", "install", name}, "Install " + name);
}

void Backend::installAllLibraries() {
    QFile f(":/qt/qml/Touchino/libraries.txt");
    if (!f.open(QIODevice::ReadOnly | QIODevice::Text)) {
        appendOutput("\n[ERROR] libraries.txt not found\n");
        return;
    }
    
    QStringList libs;
    QTextStream in(&f);
    while (!in.atEnd()) {
        QString line = in.readLine().trimmed();
        if (!line.isEmpty() && !line.startsWith('#')) libs << line;
    }

    setBusy(true);
    int total = libs.size();
    int i = 0;
    for (const QString &lib : libs) {
        emit libraryProgress(++i, total, lib);
        QProcess proc;
        proc.start("arduino-cli", {"lib", "install", lib});
        proc.waitForFinished(120000);
        appendOutput(QString::fromUtf8(proc.readAllStandardOutput()));
        appendOutput(QString::fromUtf8(proc.readAllStandardError()));
    }
    setBusy(false);
    emit jobFinished(true, "Install all libraries");
}

QVariantList Backend::installedLibraries() {
    QProcess proc;
    proc.start("arduino-cli", {"lib", "list"});
    proc.waitForFinished(4000);
    QString out = QString::fromUtf8(proc.readAllStandardOutput());
    QVariantList result;
    auto lines = out.split('\n');
    for (int i = 1; i < lines.size(); ++i) {
        QString line = lines[i].trimmed();
        if (!line.isEmpty()) result << line.split(QRegularExpression("\\s{2,}")).value(0);
    }
    return result;
}
