#pragma once
#include <QObject>
#include <QProcess>
#include <QStringList>
#include <QVariantList>

class Backend : public QObject {
    Q_OBJECT
    Q_PROPERTY(QString output READ output NOTIFY outputChanged)
    Q_PROPERTY(QStringList ports READ ports NOTIFY portsChanged)
    Q_PROPERTY(bool busy READ busy NOTIFY busyChanged)
    Q_PROPERTY(QString currentProjectDir READ currentProjectDir WRITE setCurrentProjectDir NOTIFY currentProjectDirChanged)
    Q_PROPERTY(QVariantList searchResults READ searchResults NOTIFY searchResultsChanged)

public:
    explicit Backend(QObject *parent = nullptr);

    QString output() const { return m_output; }
    QStringList ports() const { return m_ports; }
    bool busy() const { return m_busy; }
    QString currentProjectDir() const { return m_currentProjectDir; }
    QVariantList searchResults() const { return m_searchResults; }
    
    void setCurrentProjectDir(const QString &dir);

public slots:
    void saveSketch(const QString &path, const QString &code);
    QString loadSketch(const QString &path);
    void ensureSketchDir(const QString &path);
    
    void createInoFile(const QString &dirPath);
    void createHFile(const QString &dirPath);
    void createCppFile(const QString &dirPath);
    
    void createNewProject(const QString &dirPath);
    void openProject(const QString &dirPath);
    QStringList getProjectFiles(const QString &dirPath);
    
    void exportBinary(const QString &sketchDir);
    void searchLibrary(const QString &name);
    
    void refreshPorts();
    void compile(const QString &sketchDir, const QString &fqbn);
    void upload(const QString &sketchDir, const QString &fqbn, const QString &port);

    void installAllLibraries();
    void installLibrary(const QString &name);
    QVariantList installedLibraries();

signals:
    void outputChanged();
    void portsChanged();
    void busyChanged();
    void currentProjectDirChanged();
    void searchResultsChanged();
    void libraryProgress(int done, int total, const QString &name);
    void jobFinished(bool ok, const QString &what);
    void fileSaved(const QString &path);
    void fileCreated(const QString &path);

private:
    void appendOutput(const QString &text);
    void setBusy(bool b);
    void runCli(const QStringList &args, const QString &jobName);
    void createNewFile(const QString &dirPath, const QString &fileName, const QString &templateCode);

    QString m_output;
    QStringList m_ports;
    bool m_busy = false;
    QString m_currentProjectDir;
    QVariantList m_searchResults;
};
