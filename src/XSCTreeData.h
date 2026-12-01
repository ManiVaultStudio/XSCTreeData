#pragma once

#include "XSCTreeData_export.h"

#include <RawData.h>
#include <Set.h>

#include <QJsonObject>
#include <QSharedPointer>
#include <QStringList>

#include <cstdint>
#include <vector>

class InfoAction;

// Registered ManiVault data type identifier.
const mv::DataType XSCTreeType = mv::DataType(QString("XSCTree"));

/** Raw storage for the reference tree JSON and its leaf names. */
class XSCTREEDATA_EXPORT XSCTreeData : public mv::plugin::RawData
{
public:
    XSCTreeData(mv::plugin::PluginFactory* factory) : mv::plugin::RawData(factory, XSCTreeType) {}
    ~XSCTreeData() override;

    void init() override;

    /**
     * Create the dataset wrapper for this raw data.
     * @param guid Dataset identifier, used when restoring a saved dataset.
     * @return The dataset wrapper.
     */
    mv::Dataset<mv::DatasetImpl> createDataSet(const QString& guid = "") const override;

    /** Replace the tree and rebuild its alphabetically sorted leaf-name list. */
    void setTreeDataRaw(QJsonObject treeData);

    /** Replace the leaf-name list, preserving the supplied order. */
    void setTreeLeafNamesRaw(QStringList leafNames);

    /** Get mutable access to the stored tree JSON. */
    QJsonObject& getTreeDataRaw();

    /** Get mutable access to the stored leaf-name list. */
    QStringList& getTreeLeafNamesRaw();

    /** Serialize and restore the raw tree data through ManiVault variant maps. */
    void fromVariantMap(const QVariantMap& variantMap) override;
    QVariantMap toVariantMap() const override;

private:
    QJsonObject _data;
    QStringList _leafNames;
};

/** Dataset interface exposing tree structure and leaf names to other plugins. */
class XSCTREEDATA_EXPORT XSCTree : public mv::DatasetImpl
{
public:
    XSCTree(QString dataName, bool mayUnderive = true, const QString& guid = "") :
        mv::DatasetImpl(dataName, mayUnderive, guid)
    {
    }

    ~XSCTree() override = default;
    void init() override;

    mv::Dataset<mv::DatasetImpl> copy() const override
    {
        auto* treeCopy = new XSCTree(getRawDataName());
        treeCopy->setText(text());
        treeCopy->indices = indices;
        return treeCopy;
    }

    /** Delegate subset creation to ManiVault's data manager. */
    mv::Dataset<mv::DatasetImpl> createSubsetFromSelection(
        const QString& guiName,
        const mv::Dataset<mv::DatasetImpl>& parentDataSet = mv::Dataset<mv::DatasetImpl>(),
        const bool& visible = true) const override
    {
        return mv::data().createSubsetFromSelection(
            getSelection(), toSmartPointer(), guiName, parentDataSet, visible);
    }

    // Selection is intentionally unsupported; these overrides satisfy DatasetImpl.
    std::vector<std::uint32_t>& getSelectionIndices() override;
    void setSelectionIndices(const std::vector<std::uint32_t>& indices) override;
    bool canSelect() const override;
    bool canSelectAll() const override;
    bool canSelectNone() const override;
    bool canSelectInvert() const override;
    void selectAll() override;
    void selectNone() override;
    void selectInvert() override;

    /** Replace the tree and rebuild its alphabetically sorted leaf-name list. */
    void setTreeData(QJsonObject treeData);

    /** Replace the leaf-name list, preserving the supplied order. */
    void setTreeLeafNames(QStringList leafNames);

    /** Get mutable access to the stored tree JSON. */
    QJsonObject& getTreeData();

    /** Get mutable access to the stored leaf-name list. */
    QStringList& getTreeLeafNames();

    /** Serialize and restore this dataset and its associated raw data. */
    void fromVariantMap(const QVariantMap& variantMap) override;
    QVariantMap toVariantMap() const override;

    QSharedPointer<InfoAction> _infoAction;
    std::vector<unsigned int> indices;
};

/** Factory used by ManiVault to create XSCTreeData raw data instances. */
class XSCTreeDataFactory : public mv::plugin::RawDataFactory
{
    Q_INTERFACES(mv::plugin::RawDataFactory mv::plugin::PluginFactory)
    Q_OBJECT
    Q_PLUGIN_METADATA(IID "nl.BioVault.XSCTreeData" FILE "XSCTreeData.json")

public:
    XSCTreeDataFactory();
    ~XSCTreeDataFactory() override = default;

    mv::plugin::RawData* produce() override;
};
