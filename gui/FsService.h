#pragma once
#include <QQuickItem>
#include <QString>
#include <protos/filesystem.grpc.pb.h>
#include <../boxit-cli/services/service_base.h>

class FsService : public QObject, public service_base<FileSystem>
{
    Q_OBJECT
public:
    FsService(const std::shared_ptr<grpc::ChannelInterface>& channel,
              QObject* parent = nullptr):
        QObject(parent), service_base<FileSystem>(channel){};

public Q_SLOTS:
    QStringList getRoot();
    QStringList getBranch(const QString& branch);
    QStringList getRepo(const QString& branch, const QString& repo);
    QStringList parsePath(const QStringList& folders);
    bool removeFile(const QString& branch, const QString& repo, const QString& pkg);
    void sendFile(const QUrl& filename);

    bool registerPackage(const QString& branch, const QString& repo, const QString& pkg);

Q_SIGNALS:
    void progressChange(int progress);
};
