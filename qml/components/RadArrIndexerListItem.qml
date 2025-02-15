import QtQuick 2.0
import Sailfish.Silica 1.0
import QtGraphicalEffects 1.0

ListItem {
    id: root

    property int indexId
    property string name
    property string implementationName
    property string implementation
    property string configContract
    property string infoLink
    property string message
    property string messageType
    property bool enableRss
    property bool enableAutomaticSearch
    property bool enableInteractiveSearch
    property bool supportsRss
    property bool supportsSearch
    property string protocol
    property int priority
    property int downloadClientId

    contentHeight: Math.max(column.height + 2 * Theme.paddingMedium, Theme.itemSizeLarge)

    Column {
        id: column

        y: Theme.paddingMedium
        x: Theme.horizontalPageMargin
        width: parent.width - 2 * Theme.horizontalPageMargin

        Label {
            text: root.name
            font.pixelSize: Theme.fontSizeLarge
            color: Theme.highlightColor
            wrapMode: "WordWrap"
            width: parent.width
        }

        Label {
            visible: !!root.message
            text: 'message: ' + root.message
            color: Theme.highlightColor
            wrapMode: "WordWrap"
            width: parent.width
        }

        Label {
            visible: !!root.message
            text: 'messageType: ' + root.messageType
            color: Theme.highlightColor
            wrapMode: "WordWrap"
            width: parent.width
        }

        Flow {
            width: parent.width
            spacing: Theme.paddingSmall

            Badge {
                text: "RSS"
                color: (root.enableRss && root.supportsRss)
                       ? Theme.rgba(Theme.secondaryHighlightColor, Theme.highlightBackgroundOpacity)
                       : Theme.rgba(Theme.errorColor, Theme.highlightBackgroundOpacity)
            }

            Badge {
                text: "Search"
                color: root.supportsSearch
                       ? Theme.rgba(Theme.secondaryHighlightColor, Theme.highlightBackgroundOpacity)
                       : Theme.rgba(Theme.errorColor, Theme.highlightBackgroundOpacity)
            }

            Badge {
                text: "Automatic search"
                color: root.enableAutomaticSearch
                       ? Theme.rgba(Theme.secondaryHighlightColor, Theme.highlightBackgroundOpacity)
                       : Theme.rgba(Theme.errorColor, Theme.highlightBackgroundOpacity)
            }

            Badge {
                text: "Interactive search"
                color: root.enableInteractiveSearch
                       ? Theme.rgba(Theme.secondaryHighlightColor, Theme.highlightBackgroundOpacity)
                       : Theme.rgba(Theme.errorColor, Theme.highlightBackgroundOpacity)
            }
        }

        Label {
            text: 'priority: ' + root.priority
            color: Theme.highlightColor
            wrapMode: "WordWrap"
            width: parent.width
        }
    }
}
