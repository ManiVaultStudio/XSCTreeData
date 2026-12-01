#include "XSCTreeData.h"
#include "InfoAction.h"

#include <Application.h>
#include <QJsonArray>
#include <QJsonDocument>

using namespace mv;

namespace {

// A leaf is any node without a non-empty "children" array. Names are collected
// recursively, then sorted by setTreeDataRaw for callers that expect stable order.
void appendLeafNames(const QJsonObject& node, QStringList& names)
{
    const auto children = node.value("children").toArray();
    if (children.isEmpty()) {
        const auto name = node.value("name").toString();
        if (!name.isEmpty())
            names.append(name);
        return;
    }

    for (const auto& child : children) {
        if (child.isObject())
            appendLeafNames(child.toObject(), names);
    }
}

QStringList extractLeafNames(const QJsonObject& root)
{
    QStringList names;
    appendLeafNames(root, names);
    return names;
}

} // namespace

XSCTreeData::~XSCTreeData() = default;

void XSCTreeData::fromVariantMap(const QVariantMap& variantMap)
{
    RawData::fromVariantMap(variantMap);

    // Keep the established serialization key for compatibility with saved data.
    if (variantMap.contains("CSV:TreeData")) {
        const auto document = QJsonDocument::fromJson(variantMap["CSV:TreeData"].toByteArray());
        setTreeDataRaw(document.object());
    }
}

QVariantMap XSCTreeData::toVariantMap() const
{
    auto variantMap = RawData::toVariantMap();
    variantMap["CSV:TreeData"] = QJsonDocument(_data).toJson();
    return variantMap;
}

void XSCTreeData::init()
{
    // Raw tree data has no additional initialization requirements.
}

Dataset<DatasetImpl> XSCTreeData::createDataSet(const QString& guid) const
{
    return Dataset<DatasetImpl>(new XSCTree(getName(), true, guid));
}

void XSCTreeData::setTreeDataRaw(QJsonObject treeData)
{
    _data = treeData;

    // The leaf list is derived from the tree and kept alphabetically ordered.
    _leafNames = extractLeafNames(_data);
    _leafNames.sort();
}

void XSCTreeData::setTreeLeafNamesRaw(QStringList leafNames)
{
    // Unlike setTreeDataRaw, this setter preserves the supplied order.
    _leafNames = leafNames;
}

QJsonObject& XSCTreeData::getTreeDataRaw()
{
    return _data;
}

QStringList& XSCTreeData::getTreeLeafNamesRaw()
{
    return _leafNames;
}

XSCTreeDataFactory::XSCTreeDataFactory()
{
    setIconByName("sitemap");
}

mv::plugin::RawData* XSCTreeDataFactory::produce()
{
    return new XSCTreeData(this);
}

void XSCTree::init()
{
    setIconByName("sitemap");
    _infoAction = QSharedPointer<InfoAction>::create(nullptr, *this);
    addAction(*_infoAction.get());
}

std::vector<std::uint32_t>& XSCTree::getSelectionIndices()
{
    return getSelection<XSCTree>()->indices;
}

void XSCTree::setSelectionIndices(const std::vector<std::uint32_t>& /*indices*/)
{
    // Reference trees are not selectable; retain the required dataset API hook.
}

bool XSCTree::canSelect() const
{
    return false;
}

bool XSCTree::canSelectAll() const
{
    return false;
}

bool XSCTree::canSelectNone() const
{
    return false;
}

bool XSCTree::canSelectInvert() const
{
    return false;
}

void XSCTree::selectAll()
{
    // Selection is unsupported for this dataset type.
}

void XSCTree::selectNone()
{
    // Selection is unsupported for this dataset type.
}

void XSCTree::selectInvert()
{
    // Selection is unsupported for this dataset type.
}

void XSCTree::setTreeData(QJsonObject treeData)
{
    getRawData<XSCTreeData>()->setTreeDataRaw(treeData);
}

void XSCTree::setTreeLeafNames(QStringList leafNames)
{
    getRawData<XSCTreeData>()->setTreeLeafNamesRaw(leafNames);
}

QJsonObject& XSCTree::getTreeData()
{
    return getRawData<XSCTreeData>()->getTreeDataRaw();
}

QStringList& XSCTree::getTreeLeafNames()
{
    return getRawData<XSCTreeData>()->getTreeLeafNamesRaw();
}

void XSCTree::fromVariantMap(const QVariantMap& variantMap)
{
    DatasetImpl::fromVariantMap(variantMap);
    getRawData<XSCTreeData>()->fromParentVariantMap(variantMap);
    events().notifyDatasetDataSelectionChanged(this);
}

QVariantMap XSCTree::toVariantMap() const
{
    auto variantMap = DatasetImpl::toVariantMap();
    getRawData<XSCTreeData>()->insertIntoVariantMap(variantMap);
    return variantMap;
}
