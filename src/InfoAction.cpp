#include "InfoAction.h"

#include "QtTooltipKit.h"
#include "event/Event.h"

#include <QJsonDocument>
#include <QTextEdit>

using namespace mv;
using namespace mv::gui;

InfoAction::InfoAction(QObject* parent, XSCTree& tree) :
    GroupAction(parent, "Group", true),
    _clusters(&tree),
    _treeInfoAction(this, "XSCTree info"),
    _leafInfoAction(this, "Leaf info")
{
    setText(tr("Reference tree details"));

    _treeInfoAction.setIconByName("code");
    qttooltipkit::set(
        _treeInfoAction,
        tr("Tree structure"),
        tr("Inspect the source JSON, including the branches and their leaf names."));
    _treeInfoAction.setDefaultWidgetFlags(StringAction::TextEdit);

    _leafInfoAction.setIconByName("leaf");
    qttooltipkit::set(
        _leafInfoAction,
        tr("Tree leaves"),
        tr("Read the species names stored at the tips of the reference tree."));
    _leafInfoAction.setDefaultWidgetFlags(StringAction::TextEdit);

    // Both text views are for inspection only.
    const auto makeReadOnly = [](WidgetAction*, QWidget* widget) {
        if (auto* textEdit = widget->findChild<QTextEdit*>("LineEdit"))
            textEdit->setReadOnly(true);
    };
    addAction(&_leafInfoAction, -1, makeReadOnly);
    addAction(&_treeInfoAction, -1, makeReadOnly);

    const auto updateActions = [this]() {
        if (!_clusters.isValid())
            return;

        _treeInfoAction.setString(QJsonDocument(_clusters->getTreeData()).toJson());
        _leafInfoAction.setString(_clusters->getTreeLeafNames().join("\n"));
    };

    _eventListener.addSupportedEventType(static_cast<std::uint32_t>(EventType::DatasetAdded));
    _eventListener.addSupportedEventType(static_cast<std::uint32_t>(EventType::DatasetDataChanged));
    _eventListener.addSupportedEventType(static_cast<std::uint32_t>(EventType::DatasetDataSelectionChanged));

    _eventListener.registerDataEventByType(XSCTreeType, [this, updateActions](mv::DatasetEvent* dataEvent) {
        if (!_clusters.isValid() || dataEvent->getDataset() != _clusters)
            return;

        switch (dataEvent->getType()) {
            case EventType::DatasetAdded:
            case EventType::DatasetDataChanged:
            case EventType::DatasetDataSelectionChanged:
                updateActions();
                break;

            default:
                break;
        }
    });

    updateActions();
}
