#pragma once

#include "XSCTreeData.h"

#include "actions/GroupAction.h"
#include "actions/StringAction.h"
#include "event/EventListener.h"

/** Read-only action group showing the stored tree JSON and leaf names. */
class InfoAction : public mv::gui::GroupAction
{
    Q_OBJECT

public:
    InfoAction(QObject* parent, XSCTree& tree);

    mv::gui::StringAction& getTreeInfoAction() { return _treeInfoAction; }
    mv::gui::StringAction& getLeafInfoAction() { return _leafInfoAction; }

protected:
    mv::Dataset<XSCTree> _clusters;
    mv::gui::StringAction _treeInfoAction;
    mv::gui::StringAction _leafInfoAction;
    mv::EventListener _eventListener;
};
