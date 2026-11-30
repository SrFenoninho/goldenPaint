import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
import GoldenPaint

ApplicationWindow {
    id: window
    visible: true
    width: 1280
    height: 800
    minimumWidth: 1000
    minimumHeight: 600
    title: (canvasItem.currentFilePath !== "" ? canvasItem.currentFilePath.split(/[\\/]/).pop() : i18n.t("app.untitled")) +
           (canvasItem.isModified ? " *" : "") + " - Golden Paint"
    color: theme.topBarBg

    Theme {
        id: theme
        darkMode: canvasItem.darkMode
    }

    I18n {
        id: i18n
        lang: canvasItem.language
    }

    palette.window: theme.panelBg
    palette.windowText: theme.textPrimary
    palette.base: theme.inputBg
    palette.text: theme.textPrimary
    palette.button: theme.surfaceBg
    palette.buttonText: theme.textPrimary
    palette.toolTipBase: theme.tooltipBg
    palette.toolTipText: theme.tooltipText
    palette.highlight: theme.accent
    palette.highlightedText: theme.accentText

    readonly property QtObject sharedToolTip: mainRootLayout.sharedToolTip

    property alias colorDialog: colorDialog
    property alias exportDialog: exportDialog
    property alias settingsDialog: settingsDialog
    property string colorDialogTarget: "active"
    property int activeTab: 0
    property bool menuOpen: false
    property bool historyBarOpen: false
    property bool sidePanelCollapsed: false
    property bool spacePressed: false
    property bool forceClosing: false
    property string pendingAction: ""
    property string pendingOpenPath: ""
    property bool canvasLockRatio: false
    property bool canvasResampleImage: false

    function openColorDialogFor(target, col, addToPalette) {
        colorDialogTarget = target || "active"
        colorDialog.open(col, addToPalette === true)
    }

    onClosing: function(close) {
        if (!window.forceClosing && canvasItem.isModified) {
            close.accepted = false
            pendingAction = "close"
            dialogConfirmUnsaved.open()
        } else if (!canvasItem.hasRecoverySession) {
            canvasItem.clearRecoveryOnCleanExit()
        }
    }

    onMenuOpenChanged: {
        if (menuOpen) {
            historyPlaybackTimer.stop()
        }
    }

    onHasOpenModalChanged: {
        if (hasOpenModal) {
            historyPlaybackTimer.stop()
        }
    }

    onActiveTabChanged: {
        if (activeTab !== 6) {
            canvasItem.resetEffectPreview()
        }
    }

    onActiveChanged: {
        if (!active) {
            window.spacePressed = false
            canvasItem.shiftPressed = false
        }
    }

    readonly property bool isTextInputFocused: window.activeFocusItem !== null &&
        (window.activeFocusItem instanceof TextInput ||
         window.activeFocusItem instanceof TextEdit)

    readonly property bool hasOpenModal: dialogConfirmUnsaved.visible ||
        dialogConfirmFlatten.visible ||
        colorDialog.visible ||
        exportDialog.visible ||
        settingsDialog.visible ||
        recoveryDialog.visible ||
        languageWelcomeDialog.visible

    readonly property bool isEditingText: canvasItem.textBoxActive ||
        window.isTextInputFocused ||
        window.menuOpen ||
        window.hasOpenModal

    readonly property bool showSelectionPanel: canvasItem.hasSelection && !canvasItem.cropActive &&
        (canvasItem.currentTool === GoldenCanvasItem.SelectTool ||
         canvasItem.currentTool === GoldenCanvasItem.LassoTool ||
         canvasItem.hasFloatingSelection)

    FontLoader {
        id: phosphorFont
        source: "qrc:/assets/Phosphor.ttf"
    }

    Shortcut {
        sequences: ["Ctrl+Z"]
        context: Qt.ApplicationShortcut
        enabled: !window.isEditingText
        onActivated: {
            historyPlaybackTimer.stop()
            canvasItem.undo()
        }
    }

    Shortcut {
        sequences: ["Ctrl+Y", "Ctrl+Shift+Z"]
        context: Qt.ApplicationShortcut
        enabled: !window.isEditingText
        onActivated: {
            historyPlaybackTimer.stop()
            canvasItem.redo()
        }
    }

    Shortcut {
        sequences: ["Ctrl+C"]
        context: Qt.ApplicationShortcut
        enabled: !window.isEditingText
        onActivated: {
            if (canvasItem.shapeBoxActive) {
                canvasItem.copyActiveShape()
            } else {
                canvasItem.copySelection()
            }
        }
    }

    Shortcut {
        sequences: ["Ctrl+X"]
        context: Qt.ApplicationShortcut
        enabled: !window.isEditingText
        onActivated: {
            if (canvasItem.shapeBoxActive) {
                canvasItem.cutActiveShape()
            } else {
                canvasItem.cutSelection()
            }
        }
    }

    Shortcut {
        sequences: ["Ctrl+V"]
        context: Qt.ApplicationShortcut
        enabled: !window.isEditingText
        onActivated: canvasItem.pasteSelection(workspace.width, workspace.height)
    }

    Shortcut {
        sequences: ["Delete", "Backspace"]
        context: Qt.ApplicationShortcut
        enabled: !window.isEditingText
        onActivated: {
            if (canvasItem.shapeBoxActive) {
                canvasItem.cancelActiveShape()
            } else if (canvasItem.stickerBoxActive) {
                canvasItem.cancelActiveSticker()
            } else {
                canvasItem.deleteSelection()
            }
        }
    }

    Shortcut {
        sequences: ["Escape"]
        context: Qt.ApplicationShortcut
        enabled: (window.hasOpenModal || window.menuOpen || window.historyBarOpen ||
                  canvasItem.textBoxActive || canvasItem.cropActive ||
                  canvasItem.shapeBoxActive || canvasItem.stickerBoxActive || canvasItem.hasSelection) &&
                 (!window.isTextInputFocused || window.hasOpenModal || window.menuOpen || canvasItem.textBoxActive)
        onActivated: {
            if (languageWelcomeDialog.visible) {
                return
            } else if (colorDialog.visible) {
                colorDialog.close()
            } else if (recoveryDialog.visible) {
                return
            } else if (exportDialog.visible) {
                exportDialog.close()
            } else if (settingsDialog.visible) {
                settingsDialog.close()
            } else if (dialogConfirmFlatten.visible) {
                dialogConfirmFlatten.close()
                window.pendingAction = ""
                window.pendingOpenPath = ""
            } else if (dialogConfirmUnsaved.visible) {
                window.pendingAction = ""
                window.pendingOpenPath = ""
                dialogConfirmUnsaved.close()
            } else if (window.menuOpen) {
                window.menuOpen = false
            } else if (window.historyBarOpen) {
                window.historyBarOpen = false
            } else if (canvasItem.textBoxActive) {
                canvasItem.cancelTextBox()
            } else if (canvasItem.shapeBoxActive) {
                canvasItem.cancelActiveShape()
            } else if (canvasItem.stickerBoxActive) {
                canvasItem.cancelActiveSticker()
            } else if (canvasItem.cropActive) {
                canvasItem.cancelCrop()
            } else if (canvasItem.hasSelection) {
                canvasItem.clearSelection()
            }
        }
    }

    Shortcut {
        sequences: ["Return", "Enter"]
        enabled: !window.hasOpenModal && !window.menuOpen && !window.isTextInputFocused &&
                 (canvasItem.cropActive || canvasItem.shapeBoxActive ||
                  canvasItem.stickerBoxActive || canvasItem.hasFloatingSelection)
        onActivated: {
            if (canvasItem.shapeBoxActive) {
                canvasItem.commitActiveShape()
            } else if (canvasItem.stickerBoxActive) {
                canvasItem.commitActiveSticker()
            } else if (canvasItem.cropActive) {
                canvasItem.applyCrop()
            } else if (canvasItem.hasFloatingSelection) {
                canvasItem.commitFloatingSelection()
            }
        }
    }

    function flipActiveTarget(horizontal) {
        if (canvasItem.hasSelection) {
            canvasItem.flipSelection(horizontal)
        } else if (canvasItem.shapeBoxActive) {
            if (horizontal) {
                canvasItem.shapeFlipH = !canvasItem.shapeFlipH
            } else {
                canvasItem.shapeFlipV = !canvasItem.shapeFlipV
            }
        } else if (canvasItem.stickerBoxActive) {
            if (horizontal) {
                canvasItem.stickerFlipH = !canvasItem.stickerFlipH
            } else {
                canvasItem.stickerFlipV = !canvasItem.stickerFlipV
            }
        } else {
            canvasItem.flipCanvas(horizontal)
        }
    }

    Shortcut {
        sequences: ["Ctrl++", "Ctrl+="]
        enabled: !window.hasOpenModal && !window.menuOpen
        onActivated: canvasItem.setZoomAnchored(canvasItem.zoom * 1.25, workspace.width / 2, workspace.height / 2)
    }

    Shortcut {
        sequences: ["Ctrl+-"]
        enabled: !window.hasOpenModal && !window.menuOpen
        onActivated: canvasItem.setZoomAnchored(canvasItem.zoom / 1.25, workspace.width / 2, workspace.height / 2)
    }

    Shortcut {
        sequences: ["+", "="]
        context: Qt.ApplicationShortcut
        enabled: !window.isEditingText
        onActivated: canvasItem.setZoomAnchored(canvasItem.zoom * 1.25, workspace.width / 2, workspace.height / 2)
    }

    Shortcut {
        sequences: ["-"]
        context: Qt.ApplicationShortcut
        enabled: !window.isEditingText
        onActivated: canvasItem.setZoomAnchored(canvasItem.zoom / 1.25, workspace.width / 2, workspace.height / 2)
    }

    Shortcut {
        sequences: ["Ctrl+0", "Ctrl+9"]
        enabled: !window.hasOpenModal && !window.menuOpen
        onActivated: canvasItem.fitToWindow(workspace.width, workspace.height)
    }

    Shortcut {
        sequences: ["Ctrl+1"]
        enabled: !window.hasOpenModal && !window.menuOpen
        onActivated: canvasItem.resetView(workspace.width, workspace.height)
    }

    Shortcut {
        sequences: ["1"]
        context: Qt.ApplicationShortcut
        enabled: !window.isEditingText
        onActivated: canvasItem.setZoomAnchored(1.0, workspace.width / 2, workspace.height / 2)
    }

    Shortcut {
        sequences: ["2"]
        context: Qt.ApplicationShortcut
        enabled: !window.isEditingText
        onActivated: canvasItem.setZoomAnchored(2.0, workspace.width / 2, workspace.height / 2)
    }

    Shortcut {
        sequences: ["3"]
        context: Qt.ApplicationShortcut
        enabled: !window.isEditingText
        onActivated: canvasItem.setZoomAnchored(3.0, workspace.width / 2, workspace.height / 2)
    }

    Shortcut {
        sequences: ["4"]
        context: Qt.ApplicationShortcut
        enabled: !window.isEditingText
        onActivated: canvasItem.setZoomAnchored(4.0, workspace.width / 2, workspace.height / 2)
    }

    Shortcut {
        sequences: ["5"]
        context: Qt.ApplicationShortcut
        enabled: !window.isEditingText
        onActivated: canvasItem.setZoomAnchored(8.0, workspace.width / 2, workspace.height / 2)
    }

    Shortcut {
        sequences: ["6"]
        context: Qt.ApplicationShortcut
        enabled: !window.isEditingText
        onActivated: canvasItem.setZoomAnchored(16.0, workspace.width / 2, workspace.height / 2)
    }

    Shortcut {
        sequences: ["Ctrl+N"]
        enabled: !window.hasOpenModal
        onActivated: triggerNew()
    }

    Shortcut {
        sequences: ["Ctrl+O"]
        enabled: !window.hasOpenModal
        onActivated: triggerOpen()
    }

    Shortcut {
        sequences: ["Ctrl+S"]
        enabled: !window.hasOpenModal
        onActivated: triggerSave()
    }

    Shortcut {
        sequences: ["Ctrl+Shift+S"]
        enabled: !window.hasOpenModal
        onActivated: triggerSaveAs()
    }

    Shortcut {
        sequences: ["Ctrl+Shift+E"]
        enabled: !window.hasOpenModal
        onActivated: {
            window.menuOpen = false
            exportDialog.open()
        }
    }

    Shortcut {
        sequences: ["Ctrl+P"]
        enabled: !window.hasOpenModal
        onActivated: triggerPrint()
    }

    Shortcut {
        sequences: ["B"]
        context: Qt.ApplicationShortcut
        enabled: !window.isEditingText
        onActivated: {
            window.activeTab = 0
            canvasItem.currentTool = GoldenCanvasItem.PixelPenTool
        }
    }

    Shortcut {
        sequences: ["E"]
        context: Qt.ApplicationShortcut
        enabled: !window.isEditingText
        onActivated: {
            window.activeTab = 0
            canvasItem.currentTool = GoldenCanvasItem.EraserTool
        }
    }

    Shortcut {
        sequences: ["G"]
        context: Qt.ApplicationShortcut
        enabled: !window.isEditingText
        onActivated: {
            window.activeTab = 0
            canvasItem.currentTool = GoldenCanvasItem.FloodFillTool
        }
    }

    Shortcut {
        sequences: ["I"]
        context: Qt.ApplicationShortcut
        enabled: !window.isEditingText
        onActivated: {
            window.activeTab = 0
            canvasItem.currentTool = GoldenCanvasItem.EyeDropperTool
        }
    }

    Shortcut {
        sequences: ["M"]
        context: Qt.ApplicationShortcut
        enabled: !window.isEditingText
        onActivated: canvasItem.currentTool = GoldenCanvasItem.SelectTool
    }

    Shortcut {
        sequences: ["Q"]
        context: Qt.ApplicationShortcut
        enabled: !window.isEditingText
        onActivated: canvasItem.currentTool = GoldenCanvasItem.LassoTool
    }

    Shortcut {
        sequences: ["C"]
        context: Qt.ApplicationShortcut
        enabled: !window.isEditingText
        onActivated: canvasItem.currentTool = GoldenCanvasItem.CropTool
    }

    Shortcut {
        sequences: ["Tab"]
        context: Qt.ApplicationShortcut
        enabled: !window.isEditingText
        onActivated: window.sidePanelCollapsed = !window.sidePanelCollapsed
    }

    Shortcut {
        sequences: ["["]
        context: Qt.ApplicationShortcut
        enabled: !window.isEditingText
        onActivated: {
            if (canvasItem.currentTool === GoldenCanvasItem.EraserTool) {
                canvasItem.eraserSize = Math.max(1, canvasItem.eraserSize - 1)
            } else {
                canvasItem.brushSize = Math.max(1, canvasItem.brushSize - 1)
            }
        }
    }

    Shortcut {
        sequences: ["]"]
        context: Qt.ApplicationShortcut
        enabled: !window.isEditingText
        onActivated: {
            if (canvasItem.currentTool === GoldenCanvasItem.EraserTool) {
                canvasItem.eraserSize = Math.min(100, canvasItem.eraserSize + 1)
            } else {
                canvasItem.brushSize = Math.min(100, canvasItem.brushSize + 1)
            }
        }
    }

    Shortcut {
        sequences: ["Shift+H"]
        context: Qt.ApplicationShortcut
        enabled: !window.isEditingText
        onActivated: window.flipActiveTarget(true)
    }

    Shortcut {
        sequences: ["Shift+V"]
        context: Qt.ApplicationShortcut
        enabled: !window.isEditingText
        onActivated: window.flipActiveTarget(false)
    }

    Shortcut {
        sequences: ["Shift+N"]
        context: Qt.ApplicationShortcut
        enabled: !window.isEditingText
        onActivated: canvasItem.addLayer()
    }

    Shortcut {
        sequences: ["Ctrl+'"]
        context: Qt.ApplicationShortcut
        enabled: !window.isEditingText
        onActivated: canvasItem.showPixelGridSetting = !canvasItem.showPixelGridSetting
    }

    Shortcut {
        sequences: ["Ctrl+A"]
        context: Qt.ApplicationShortcut
        enabled: !window.isEditingText
        onActivated: {
            canvasItem.setSelection(0, 0, canvasItem.canvasWidth, canvasItem.canvasHeight)
            canvasItem.currentTool = GoldenCanvasItem.SelectTool
        }
    }

    Shortcut {
        sequences: ["Ctrl+D"]
        context: Qt.ApplicationShortcut
        enabled: !window.isEditingText
        onActivated: canvasItem.clearSelection()
    }

    Shortcut {
        sequences: ["T"]
        context: Qt.ApplicationShortcut
        enabled: !window.isEditingText
        onActivated: {
            window.activeTab = 3
            canvasItem.currentTool = GoldenCanvasItem.TextTool
        }
    }

    Shortcut {
        sequences: ["L"]
        context: Qt.ApplicationShortcut
        enabled: !window.isEditingText
        onActivated: {
            window.activeTab = 4
            canvasItem.shapeType = 0
            canvasItem.currentTool = GoldenCanvasItem.ShapeTool
        }
    }

    Shortcut {
        sequences: ["U"]
        context: Qt.ApplicationShortcut
        enabled: !window.isEditingText
        onActivated: {
            window.activeTab = 4
            canvasItem.shapeType = 4
            canvasItem.currentTool = GoldenCanvasItem.ShapeTool
        }
    }

    Shortcut {
        sequences: ["Shift+U"]
        context: Qt.ApplicationShortcut
        enabled: !window.isEditingText
        onActivated: {
            window.activeTab = 4
            canvasItem.shapeType = 6
            canvasItem.currentTool = GoldenCanvasItem.ShapeTool
        }
    }

    Shortcut {
        sequences: ["X"]
        context: Qt.ApplicationShortcut
        enabled: !window.isEditingText
        onActivated: {
            var cur = canvasItem.activeColor
            canvasItem.activeColor = (cur === "#000000" || cur == "#000000" ? "#ffffff" : "#000000")
        }
    }

    function triggerNew() {
        if (canvasItem.isModified) {
            pendingAction = "new"
            dialogConfirmUnsaved.open()
        } else {
            canvasItem.newDocument()
            menuOpen = false
        }
    }

    function stripFileExtension(path) {
        var sepIdx = Math.max(path.lastIndexOf("/"), path.lastIndexOf("\\"))
        var dotIdx = path.lastIndexOf(".")
        return (dotIdx > sepIdx + 1) ? path.substring(0, dotIdx) : path
    }

    function triggerOpen() {
        if (canvasItem.isModified) {
            pendingAction = "open"
            dialogConfirmUnsaved.open()
        } else {
            var file = canvasItem.getOpenFileNameNative(i18n.t("dialog.openTitle"), i18n.t("dialog.openFilter"))
            if (file && file !== "") {
                if (canvasItem.openFile(file)) {
                    canvasItem.fitToWindow(workspace.width, workspace.height)
                    menuOpen = false
                }
            }
        }
    }

    function triggerInsert() {
        var file = canvasItem.getOpenFileNameNative(i18n.t("dialog.insertTitle"), i18n.t("dialog.insertFilter"))
        if (file && file !== "") {
            if (canvasItem.insertImageAsSelection(file, workspace.width, workspace.height)) {
                menuOpen = false
            }
        }
    }

    function triggerSave() {
        if (canvasItem.currentFilePath !== "") {
            if (canvasItem.layerCount > 1 && !canvasItem.currentFilePath.toLowerCase().endsWith(".ora")) {
                dialogConfirmFlatten.targetPath = canvasItem.currentFilePath
                dialogConfirmFlatten.open()
                return false
            }
            var ok = canvasItem.saveFile(canvasItem.currentFilePath)
            if (ok) {
                menuOpen = false
            }
            return ok
        }
        return triggerSaveAs()
    }

    function triggerSaveAs() {
        var defName = canvasItem.currentFilePath !== "" ? canvasItem.currentFilePath : i18n.t("dialog.saveProjectDefault")
        if (!defName.toLowerCase().endsWith(".ora")) {
            defName = stripFileExtension(defName) + ".ora"
        }
        var file = canvasItem.getSaveFileNameNative(i18n.t("dialog.saveProjectTitle"), defName, i18n.t("dialog.saveProjectFilter"))
        if (file && file !== "") {
            if (canvasItem.layerCount > 1 && !file.toLowerCase().endsWith(".ora")) {
                dialogConfirmFlatten.targetPath = file
                dialogConfirmFlatten.open()
                return false
            }
            if (canvasItem.saveFile(file)) {
                menuOpen = false
                return true
            }
        }
        return false
    }

    function triggerSaveAsImage() {
        var baseName = i18n.t("dialog.saveImageDefault")
        if (canvasItem.currentFilePath !== "") {
            baseName = stripFileExtension(canvasItem.currentFilePath) + ".png"
        }
        var file = canvasItem.getSaveFileNameNative(i18n.t("dialog.saveImageTitle"), baseName, i18n.t("dialog.saveImageFilter"))
        if (file && file !== "") {
            if (canvasItem.layerCount > 1 && !file.toLowerCase().endsWith(".ora")) {
                dialogConfirmFlatten.targetPath = file
                dialogConfirmFlatten.open()
            } else if (canvasItem.saveFile(file)) {
                menuOpen = false
            }
        }
    }

    function triggerPrint() {
        menuOpen = false
        canvasItem.printCanvas()
    }

    function openSpecificPath(filePath) {
        if (!filePath || filePath === "") return false
        if (canvasItem.isModified) {
            pendingAction = "openPath"
            pendingOpenPath = filePath
            dialogConfirmUnsaved.open()
            return false
        }
        if (canvasItem.openFile(filePath)) {
            canvasItem.fitToWindow(workspace.width, workspace.height)
            menuOpen = false
            return true
        }
        return false
    }

    function isSupportedDropFile(path) {
        var low = canvasItem.urlToLocalPath(String(path || "")).toLowerCase()
        return low.endsWith(".ora") || low.endsWith(".png") || low.endsWith(".jpg") ||
               low.endsWith(".jpeg") || low.endsWith(".bmp") || low.endsWith(".webp") ||
               low.endsWith(".tiff") || low.endsWith(".tif") || low.endsWith(".svg")
    }

    function handleDroppedFile(rawPath) {
        if (window.hasOpenModal) {
            return false
        }
        var path = canvasItem.urlToLocalPath(String(rawPath || ""))
        if (!isSupportedDropFile(path)) {
            return false
        }
        var isSvg = path.toLowerCase().endsWith(".svg")
        var isOra = path.toLowerCase().endsWith(".ora")
        if (!canvasItem.isModified) {
            if (isSvg) {
                var insertedSvg = canvasItem.insertImageAsSelection(path, workspace.width, workspace.height)
                if (insertedSvg) {
                    menuOpen = false
                }
                return insertedSvg
            }
            if (canvasItem.openFile(path)) {
                canvasItem.fitToWindow(workspace.width, workspace.height)
                menuOpen = false
                return true
            }
            return false
        }
        if (isOra) {
            pendingAction = "openPath"
            pendingOpenPath = path
            dialogConfirmUnsaved.open()
            return true
        }
        var inserted = canvasItem.insertImageAsSelection(path, workspace.width, workspace.height)
        if (inserted) {
            menuOpen = false
        }
        return inserted
    }

    function executePendingAction() {
        if (pendingAction === "new") {
            canvasItem.newDocument()
            menuOpen = false
        } else if (pendingAction === "open") {
            var file = canvasItem.getOpenFileNameNative(i18n.t("dialog.openTitle"), i18n.t("dialog.openFilter"))
            if (file && file !== "") {
                if (canvasItem.openFile(file)) {
                    canvasItem.fitToWindow(workspace.width, workspace.height)
                    menuOpen = false
                }
            }
        } else if (pendingAction === "openPath") {
            var targetPath = pendingOpenPath
            pendingOpenPath = ""
            if (targetPath !== "" && canvasItem.openFile(targetPath)) {
                canvasItem.fitToWindow(workspace.width, workspace.height)
                menuOpen = false
            }
        } else if (pendingAction === "close") {
            pendingAction = ""
            canvasItem.clearRecoveryOnCleanExit()
            window.forceClosing = true
            window.close()
            return
        }
        pendingAction = ""
    }

    ColumnLayout {
        id: mainRootLayout
        anchors.fill: parent
        spacing: 0

        readonly property QtObject sharedToolTip: ToolTip.toolTip

        Binding {
            target: mainRootLayout.sharedToolTip
            property: "leftPadding"
            value: 10
            when: mainRootLayout.sharedToolTip !== null
        }
        Binding {
            target: mainRootLayout.sharedToolTip
            property: "rightPadding"
            value: 10
            when: mainRootLayout.sharedToolTip !== null
        }
        Binding {
            target: mainRootLayout.sharedToolTip
            property: "topPadding"
            value: 6
            when: mainRootLayout.sharedToolTip !== null
        }
        Binding {
            target: mainRootLayout.sharedToolTip
            property: "bottomPadding"
            value: 6
            when: mainRootLayout.sharedToolTip !== null
        }
        Binding {
            target: mainRootLayout.sharedToolTip ? mainRootLayout.sharedToolTip.background : null
            property: "color"
            value: theme.tooltipBg
            when: mainRootLayout.sharedToolTip !== null && mainRootLayout.sharedToolTip.background !== null
        }
        Binding {
            target: mainRootLayout.sharedToolTip ? mainRootLayout.sharedToolTip.background : null
            property: "border.color"
            value: theme.tooltipBorder
            when: mainRootLayout.sharedToolTip !== null && mainRootLayout.sharedToolTip.background !== null
        }
        Binding {
            target: mainRootLayout.sharedToolTip ? mainRootLayout.sharedToolTip.background : null
            property: "border.width"
            value: 1
            when: mainRootLayout.sharedToolTip !== null && mainRootLayout.sharedToolTip.background !== null
        }
        Binding {
            target: mainRootLayout.sharedToolTip ? mainRootLayout.sharedToolTip.background : null
            property: "radius"
            value: 4
            when: mainRootLayout.sharedToolTip !== null && mainRootLayout.sharedToolTip.background !== null
        }
        Binding {
            target: mainRootLayout.sharedToolTip ? mainRootLayout.sharedToolTip.contentItem : null
            property: "color"
            value: theme.tooltipText
            when: mainRootLayout.sharedToolTip !== null && mainRootLayout.sharedToolTip.contentItem !== null
        }
        Binding {
            target: mainRootLayout.sharedToolTip ? mainRootLayout.sharedToolTip.contentItem : null
            property: "font.pixelSize"
            value: 12
            when: mainRootLayout.sharedToolTip !== null && mainRootLayout.sharedToolTip.contentItem !== null
        }

        // Barra superior
        Rectangle {
            id: topBar
            objectName: "topBar"
            Layout.fillWidth: true
            Layout.preferredHeight: 64
            color: theme.topBarBg

            component TopNavButton : Button {
                id: navBtn
                property string iconGlyph: ""
                property url iconSource: ""
                implicitWidth: 74
                implicitHeight: 64
                padding: 0
                topPadding: 4
                bottomPadding: 5
                flat: true

                contentItem: Item {
                    Column {
                        id: navBtnContent
                        spacing: 3
                        anchors.centerIn: parent

                        Image {
                            visible: navBtn.iconSource.toString() !== ""
                            anchors.horizontalCenter: parent.horizontalCenter
                            source: navBtn.iconSource
                            width: 24
                            height: 24
                            sourceSize.width: 48
                            sourceSize.height: 48
                            fillMode: Image.PreserveAspectFit
                            smooth: true
                            mipmap: true
                            opacity: navBtn.highlighted ? 1.0 : 0.82
                        }

                        Text {
                            visible: navBtn.iconSource.toString() === ""
                            anchors.horizontalCenter: parent.horizontalCenter
                            text: navBtn.iconGlyph
                            font.family: phosphorFont.name
                            font.pixelSize: 22
                            font.bold: navBtn.highlighted
                            color: navBtn.highlighted ? "#FFFFFF" : "#D0D0D0"
                        }

                        Text {
                            anchors.horizontalCenter: parent.horizontalCenter
                            text: navBtn.text
                            font.pixelSize: 10
                            font.bold: navBtn.highlighted
                            color: navBtn.highlighted ? "#FFFFFF" : "#D0D0D0"
                        }
                    }
                }

                background: Rectangle {
                    color: navBtn.hovered && !navBtn.highlighted ? theme.topBarHover : "transparent"

                    Rectangle {
                        anchors.bottom: parent.bottom
                        anchors.left: parent.left
                        anchors.right: parent.right
                        height: 3
                        color: theme.accentBright
                        visible: navBtn.highlighted
                    }
                }
            }

            component TopBarActionButton : Button {
                id: barActBtn
                implicitWidth: 38
                implicitHeight: 38
                padding: 0
                flat: true
                contentItem: Text {
                    text: barActBtn.text
                    font.family: phosphorFont.name
                    font.pixelSize: 20
                    font.bold: barActBtn.highlighted
                    color: barActBtn.enabled ? (barActBtn.highlighted ? theme.accentBright : "#FFFFFF") : "#666666"
                    horizontalAlignment: Text.AlignHCenter
                    verticalAlignment: Text.AlignVCenter
                }
                background: Rectangle {
                    color: barActBtn.hovered && !barActBtn.highlighted ? theme.topBarHover : "transparent"
                    radius: 4
                }
            }

            function prepareTabSwitch(keepText, keepShape, keepSticker) {
                if (!keepText && canvasItem.textBoxActive) canvasItem.commitTextBox()
                if (!keepShape && canvasItem.shapeBoxActive) canvasItem.commitActiveShape()
                if (!keepSticker && canvasItem.stickerBoxActive) canvasItem.commitActiveSticker()
                if (canvasItem.cropActive) canvasItem.cancelCrop()
                if (canvasItem.hasFloatingSelection) canvasItem.commitFloatingSelection()
            }

            RowLayout {
                anchors.fill: parent
                anchors.leftMargin: 12
                anchors.rightMargin: 12
                spacing: 6

                Button {
                    id: btnMenu
                    objectName: "btnMenu"
                    property string iconGlyph: "\ue2f0"
                    text: i18n.t("app.menu")
                    implicitWidth: 88
                    implicitHeight: 40
                    padding: 0
                    flat: true
                    highlighted: window.menuOpen
                    onClicked: window.menuOpen = !window.menuOpen

                    contentItem: Row {
                        spacing: 8
                        anchors.centerIn: parent
                        Text {
                            text: btnMenu.iconGlyph
                            font.family: phosphorFont.name
                            font.pixelSize: 18
                            color: "#FFFFFF"
                            anchors.verticalCenter: parent.verticalCenter
                        }
                        Text {
                            text: btnMenu.text
                            font.pixelSize: 12
                            font.bold: true
                            color: "#FFFFFF"
                            anchors.verticalCenter: parent.verticalCenter
                        }
                    }

                    background: Rectangle {
                        radius: 4
                        color: btnMenu.highlighted ? theme.accent : (btnMenu.hovered ? theme.topBarHover : "transparent")
                    }
                }

                RowLayout {
                    id: topNavRow
                    objectName: "topNavRow"
                    spacing: 4

                    TopNavButton {
                        id: btnTabBrushes
                        objectName: "btnTabBrushes"
                        iconGlyph: "\ue6f0"
                        text: i18n.t("tab.brushes")
                        highlighted: window.activeTab === 0
                        onClicked: {
                            topBar.prepareTabSwitch(false, false, false)
                            window.activeTab = 0
                            if (canvasItem.currentTool === GoldenCanvasItem.TextTool ||
                                canvasItem.currentTool === GoldenCanvasItem.ShapeTool ||
                                canvasItem.currentTool === GoldenCanvasItem.StickerTool ||
                                canvasItem.currentTool === GoldenCanvasItem.SelectTool ||
                                canvasItem.currentTool === GoldenCanvasItem.LassoTool) {
                                canvasItem.currentTool = GoldenCanvasItem.MarkerTool
                            }
                        }
                    }

                    TopNavButton {
                        id: btnTabShapes
                        objectName: "btnTabShapes"
                        iconSource: "qrc:/assets/icons/brancos/formas-2d.svg"
                        text: i18n.t("tab.shapes")
                        highlighted: window.activeTab === 4
                        onClicked: {
                            topBar.prepareTabSwitch(false, true, false)
                            window.activeTab = 4
                            canvasItem.currentTool = GoldenCanvasItem.ShapeTool
                        }
                    }

                    TopNavButton {
                        id: btnTabStickers
                        objectName: "btnTabStickers"
                        iconSource: "qrc:/assets/icons/brancos/autocolagem.svg"
                        text: i18n.t("tab.stickers")
                        highlighted: window.activeTab === 5
                        onClicked: {
                            topBar.prepareTabSwitch(false, false, true)
                            window.activeTab = 5
                            canvasItem.currentTool = GoldenCanvasItem.StickerTool
                        }
                    }

                    TopNavButton {
                        id: btnTabText
                        objectName: "btnTabText"
                        iconSource: "qrc:/assets/icons/brancos/texto.svg"
                        text: i18n.t("tab.text")
                        highlighted: window.activeTab === 3
                        onClicked: {
                            topBar.prepareTabSwitch(true, false, false)
                            window.activeTab = 3
                            canvasItem.currentTool = GoldenCanvasItem.TextTool
                        }
                    }

                    TopNavButton {
                        id: btnTabEffects
                        objectName: "btnTabEffects"
                        iconSource: "qrc:/assets/icons/brancos/efeitos.svg"
                        text: i18n.t("tab.effects")
                        highlighted: window.activeTab === 6
                        onClicked: {
                            topBar.prepareTabSwitch(false, false, false)
                            window.activeTab = 6
                            if (canvasItem.currentTool === GoldenCanvasItem.SelectTool ||
                                canvasItem.currentTool === GoldenCanvasItem.LassoTool) {
                                canvasItem.currentTool = GoldenCanvasItem.MarkerTool
                            }
                        }
                    }

                    TopNavButton {
                        id: btnTabCanvas
                        objectName: "btnTabCanvas"
                        iconGlyph: "\ue626"
                        text: i18n.t("tab.canvas")
                        highlighted: window.activeTab === 1
                        onClicked: {
                            topBar.prepareTabSwitch(false, false, false)
                            window.activeTab = 1
                            if (canvasItem.currentTool === GoldenCanvasItem.SelectTool ||
                                canvasItem.currentTool === GoldenCanvasItem.LassoTool) {
                                canvasItem.currentTool = GoldenCanvasItem.MarkerTool
                            }
                        }
                    }

                    TopNavButton {
                        id: btnTabLayers
                        objectName: "btnTabLayers"
                        iconGlyph: "\ue466"
                        text: i18n.t("tab.layers")
                        highlighted: window.activeTab === 2
                        onClicked: {
                            topBar.prepareTabSwitch(false, false, false)
                            window.activeTab = 2
                            if (canvasItem.currentTool === GoldenCanvasItem.SelectTool ||
                                canvasItem.currentTool === GoldenCanvasItem.LassoTool) {
                                canvasItem.currentTool = GoldenCanvasItem.MarkerTool
                            }
                        }
                    }
                }

                Item { Layout.fillWidth: true }

                RowLayout {
                    Layout.alignment: Qt.AlignRight
                    spacing: 4

                    TopBarActionButton {
                        id: btnPasteTop
                        objectName: "btnPasteTop"
                        text: "\ue196"
                        ToolTip.visible: hovered
                        ToolTip.text: i18n.t("topbar.pasteTip")
                        onClicked: canvasItem.pasteSelection(workspace.width, workspace.height)
                    }

                    TopBarActionButton {
                        id: btnUndo
                        objectName: "btnUndo"
                        text: "\ue014"
                        ToolTip.visible: hovered
                        ToolTip.text: i18n.t("topbar.undoTip")
                        enabled: canvasItem.canUndo
                        onClicked: {
                            historyPlaybackTimer.stop()
                            canvasItem.undo()
                        }
                    }

                    TopBarActionButton {
                        id: btnHistory
                        objectName: "btnHistory"
                        text: "\ue1a0"
                        ToolTip.visible: hovered
                        ToolTip.text: i18n.t("topbar.history")
                        highlighted: window.historyBarOpen
                        onClicked: window.historyBarOpen = !window.historyBarOpen
                    }

                    TopBarActionButton {
                        id: btnRedo
                        objectName: "btnRedo"
                        text: "\ue016"
                        ToolTip.visible: hovered
                        ToolTip.text: i18n.t("topbar.redoTip")
                        enabled: canvasItem.canRedo
                        onClicked: {
                            historyPlaybackTimer.stop()
                            canvasItem.redo()
                        }
                    }
                }
            }
        }

        Rectangle {
            id: historyBar
            objectName: "historyBar"
            Layout.fillWidth: true
            Layout.preferredHeight: 40
            height: 40
            color: theme.historyBarBg
            visible: window.historyBarOpen

            onVisibleChanged: {
                if (!visible) {
                    historyPlaybackTimer.stop()
                }
            }

            Timer {
                id: historyPlaybackTimer
                objectName: "historyPlaybackTimer"
                interval: 220
                repeat: true
                onTriggered: {
                    if (canvasItem.historyIndex < canvasItem.historyCount) {
                        canvasItem.goToHistoryIndex(canvasItem.historyIndex + 1)
                    } else {
                        stop()
                    }
                }
            }

            RowLayout {
                anchors.fill: parent
                anchors.leftMargin: 16
                anchors.rightMargin: 16
                spacing: 12

                Text {
                    text: i18n.t("topbar.history")
                    font.pixelSize: 12
                    font.bold: true
                    color: "#FFFFFF"
                }

                TopBarActionButton {
                    id: btnHistoryPlay
                    objectName: "btnHistoryPlay"
                    implicitWidth: 32
                    implicitHeight: 32
                    text: historyPlaybackTimer.running ? "\ue39e" : "\ue3d0"
                    enabled: canvasItem.historyCount > 0
                    ToolTip.visible: hovered
                    ToolTip.text: historyPlaybackTimer.running ? i18n.t("topbar.pauseHistory") : i18n.t("topbar.playHistory")
                    onClicked: {
                        if (historyPlaybackTimer.running) {
                            historyPlaybackTimer.stop()
                        } else {
                            if (canvasItem.historyIndex >= canvasItem.historyCount) {
                                canvasItem.goToHistoryIndex(0)
                            }
                            historyPlaybackTimer.start()
                        }
                    }
                }

                FluentSlider {
                    id: sliderHistory
                    objectName: "sliderHistory"
                    Layout.fillWidth: true
                    from: 0
                    to: Math.max(1, canvasItem.historyCount)
                    stepSize: 1
                    live: true
                    enabled: canvasItem.historyCount > 0

                    function applyValue() {
                        historyPlaybackTimer.stop()
                        canvasItem.goToHistoryIndex(Math.round(value))
                    }

                    onMoved: applyValue()
                    onValueChanged: {
                        if (pressed) {
                            applyValue()
                        }
                    }

                    Binding {
                        target: sliderHistory
                        property: "value"
                        value: canvasItem.historyIndex
                        when: !sliderHistory.pressed
                        restoreMode: Binding.RestoreBindingOrValue
                    }
                }

                Text {
                    text: canvasItem.historyIndex + " / " + canvasItem.historyCount
                    font.pixelSize: 11
                    color: "#D0D0D0"
                }

                TopBarActionButton {
                    id: btnCloseHistory
                    objectName: "btnCloseHistory"
                    implicitWidth: 32
                    implicitHeight: 32
                    text: "\ue4f6"
                    ToolTip.visible: hovered
                    ToolTip.text: i18n.t("topbar.close")
                    onClicked: window.historyBarOpen = false
                }
            }
        }

        // Zona central e painel lateral
        RowLayout {
            Layout.fillWidth: true
            Layout.fillHeight: true
            spacing: 0

            ColumnLayout {
                id: workspaceColumn
                Layout.fillWidth: true
                Layout.fillHeight: true
                spacing: 0

                Rectangle {
                    id: contextSubBar
                    objectName: "contextSubBar"
                    Layout.fillWidth: true
                    Layout.preferredHeight: 44
                    color: theme.subBarBg
                    z: 20

                    component SubBarToolButton : Button {
                        id: subBtn
                        property string labelText: ""
                        flat: true
                        hoverEnabled: true
                        leftPadding: 8
                        rightPadding: 8
                        topPadding: 0
                        bottomPadding: 0
                        implicitHeight: 34
                        Layout.preferredHeight: 34

                        background: Rectangle {
                            radius: 4
                            color: subBtn.highlighted ? theme.selectionBg : (subBtn.down ? theme.subBarPressed : (subBtn.hovered ? theme.subBarHover : "transparent"))
                            border.color: subBtn.highlighted ? theme.accent : "transparent"
                            border.width: subBtn.highlighted ? 1 : 0
                        }

                        contentItem: Row {
                            spacing: 5
                            anchors.centerIn: parent

                            Text {
                                text: subBtn.text
                                font.family: phosphorFont.name
                                font.pixelSize: 16
                                color: subBtn.highlighted ? theme.selectionText : theme.textPrimary
                                anchors.verticalCenter: parent.verticalCenter
                            }

                            Text {
                                text: subBtn.labelText
                                font.pixelSize: 11
                                font.bold: subBtn.highlighted
                                color: subBtn.highlighted ? theme.selectionText : theme.textPrimary
                                anchors.verticalCenter: parent.verticalCenter
                            }
                        }
                    }

                    RowLayout {
                        anchors.fill: parent
                        anchors.leftMargin: 8
                        anchors.rightMargin: 8
                        spacing: 4

                        SubBarToolButton {
                            id: btnToolSelect
                            objectName: "btnToolSelect"
                            text: "\ue69a"
                            labelText: i18n.t("subbar.select")
                            ToolTip.visible: hovered
                            ToolTip.text: i18n.t("subbar.selectTip")
                            highlighted: canvasItem.currentTool === GoldenCanvasItem.SelectTool
                            onClicked: canvasItem.currentTool = GoldenCanvasItem.SelectTool
                        }

                        SubBarToolButton {
                            id: btnToolLasso
                            objectName: "btnToolLasso"
                            text: "\uedc6"
                            labelText: i18n.t("subbar.lasso")
                            ToolTip.visible: hovered
                            ToolTip.text: i18n.t("subbar.lassoTip")
                            highlighted: canvasItem.currentTool === GoldenCanvasItem.LassoTool
                            onClicked: canvasItem.currentTool = GoldenCanvasItem.LassoTool
                        }

                        SubBarToolButton {
                            id: btnToolCrop
                            objectName: "btnToolCrop"
                            text: "\ue1d4"
                            labelText: i18n.t("subbar.crop")
                            ToolTip.visible: hovered
                            ToolTip.text: i18n.t("subbar.cropTip")
                            highlighted: canvasItem.currentTool === GoldenCanvasItem.CropTool || canvasItem.cropActive
                            onClicked: canvasItem.currentTool = GoldenCanvasItem.CropTool
                        }

                        Item { Layout.fillWidth: true }

                        ZoomControls {
                            Layout.alignment: Qt.AlignVCenter
                        }

                        Button {
                            id: btnToggleSidePanel
                            objectName: "btnToggleSidePanel"
                            text: "\uec24"
                            flat: true
                            hoverEnabled: true
                            padding: 0
                            implicitWidth: 32
                            implicitHeight: 32
                            Layout.preferredWidth: 32
                            Layout.preferredHeight: 32
                            highlighted: !window.sidePanelCollapsed
                            ToolTip.visible: hovered
                            ToolTip.text: window.sidePanelCollapsed ? i18n.t("subbar.showPanelTip") : i18n.t("subbar.hidePanelTip")
                            onClicked: window.sidePanelCollapsed = !window.sidePanelCollapsed

                            contentItem: Text {
                                text: btnToggleSidePanel.text
                                font.family: phosphorFont.name
                                font.pixelSize: 17
                                color: btnToggleSidePanel.highlighted ? theme.selectionText : theme.textPrimary
                                horizontalAlignment: Text.AlignHCenter
                                verticalAlignment: Text.AlignVCenter
                            }

                            background: Rectangle {
                                radius: 4
                                color: btnToggleSidePanel.hovered ? theme.subBarHover : "transparent"
                            }
                        }
                    }

                    Rectangle {
                        anchors.left: parent.left
                        anchors.right: parent.right
                        anchors.bottom: parent.bottom
                        height: 1
                        color: theme.divider
                    }
                }

                Rectangle {
                    id: workspace
                objectName: "workspace"
                Layout.fillWidth: true
                Layout.fillHeight: true
                color: theme.viewportBg
                clip: true
                focus: true

                property bool initialCentered: false
                property real lastTrackedWidth: 0

                function centerInitialView() {
                    if (!initialCentered && width > 0 && height > 0) {
                        initialCentered = true
                        lastTrackedWidth = width
                        if (canvasItem.currentFilePath !== "") {
                            canvasItem.fitToWindow(width, height)
                        } else {
                            canvasItem.resetView(width, height)
                        }
                    } else if (initialCentered && width > 0 && lastTrackedWidth > 0 && width !== lastTrackedWidth) {
                        canvasItem.panBy((width - lastTrackedWidth) * 0.5, 0)
                        lastTrackedWidth = width
                    }
                }

                function handleCursor(modeX, modeY) {
                    if ((modeX === -1 && modeY === -1) || (modeX === 1 && modeY === 1)) return Qt.SizeFDiagCursor
                    if ((modeX === 1 && modeY === -1) || (modeX === -1 && modeY === 1)) return Qt.SizeBDiagCursor
                    if (modeX !== 0 && modeY === 0) return Qt.SizeHorCursor
                    return Qt.SizeVerCursor
                }

                function rotatedBounds(rect, deg) {
                    var cx = canvasItem.panX + (rect.x + rect.width * 0.5) * canvasItem.zoom
                    var cy = canvasItem.panY + (rect.y + rect.height * 0.5) * canvasItem.zoom
                    var w = rect.width * canvasItem.zoom
                    var h = rect.height * canvasItem.zoom
                    var rad = deg * Math.PI / 180.0
                    var c = Math.abs(Math.cos(rad))
                    var s = Math.abs(Math.sin(rad))
                    var bw = w * c + h * s
                    var bh = w * s + h * c
                    return Qt.rect(cx - bw * 0.5, cy - bh * 0.5, bw, bh)
                }

                function resizeRotatedRect(startRect, rotDeg, modeX, modeY, canvasPt, keepRatio, minSize) {
                    var sw = startRect.width
                    var sh = startRect.height
                    var scx = startRect.x + sw * 0.5
                    var scy = startRect.y + sh * 0.5
                    var rad = rotDeg * Math.PI / 180.0
                    var cosA = Math.cos(rad)
                    var sinA = Math.sin(rad)
                    var vx = canvasPt.x - scx
                    var vy = canvasPt.y - scy
                    var lx = vx * cosA + vy * sinA
                    var ly = -vx * sinA + vy * cosA

                    var left = -sw * 0.5
                    var right = sw * 0.5
                    var top = -sh * 0.5
                    var bottom = sh * 0.5

                    if (modeX === -1) {
                        left = Math.min(right - minSize, lx)
                    } else if (modeX === 1) {
                        right = Math.max(left + minSize, lx)
                    }
                    if (modeY === -1) {
                        top = Math.min(bottom - minSize, ly)
                    } else if (modeY === 1) {
                        bottom = Math.max(top + minSize, ly)
                    }

                    var nw = right - left
                    var nh = bottom - top
                    if (keepRatio && sh > 0 && modeX !== 0 && modeY !== 0) {
                        var ratio = sw / sh
                        nh = Math.max(minSize, nw / ratio)
                        if (modeY === -1) {
                            top = bottom - nh
                        } else {
                            bottom = top + nh
                        }
                    }

                    var dLocalX = (left + right) * 0.5
                    var dLocalY = (top + bottom) * 0.5
                    var ncx = scx + dLocalX * cosA - dLocalY * sinA
                    var ncy = scy + dLocalX * sinA + dLocalY * cosA
                    var rw = Math.max(minSize, Math.round(nw))
                    var rh = Math.max(minSize, Math.round(nh))
                    return Qt.rect(Math.round(ncx - rw * 0.5), Math.round(ncy - rh * 0.5), rw, rh)
                }

                onWidthChanged: centerInitialView()
                onHeightChanged: centerInitialView()
                Component.onCompleted: centerInitialView()

                onActiveFocusChanged: {
                    if (!activeFocus) {
                        window.spacePressed = false
                        canvasItem.shiftPressed = false
                    }
                }

                Keys.onPressed: function(event) {
                    if (event.key === Qt.Key_Space && !event.isAutoRepeat) {
                        window.spacePressed = true
                    } else if (event.key === Qt.Key_Shift && !event.isAutoRepeat) {
                        canvasItem.shiftPressed = true
                    }
                }
                Keys.onReleased: function(event) {
                    if (event.key === Qt.Key_Space && !event.isAutoRepeat) {
                        window.spacePressed = false
                    } else if (event.key === Qt.Key_Shift && !event.isAutoRepeat) {
                        canvasItem.shiftPressed = false
                    }
                }

                PinchHandler {
                    id: workspacePinchHandler
                    target: null
                    property real startZoom: 1.0
                    onActiveChanged: {
                        if (active) {
                            startZoom = canvasItem.zoom
                        }
                    }
                    onActiveScaleChanged: {
                        if (active) {
                            canvasItem.setZoomAnchored(startZoom * activeScale, centroid.position.x, centroid.position.y)
                        }
                    }
                }

                MouseArea {
                    id: workspacePanArea
                    anchors.fill: parent
                    acceptedButtons: Qt.LeftButton | Qt.MiddleButton
                    property point lastPos: Qt.point(0, 0)
                    property bool isPanning: false

                    cursorShape: isPanning ? Qt.ClosedHandCursor : (window.spacePressed ? Qt.OpenHandCursor : Qt.ArrowCursor)

                    onPressed: function(mouse) {
                        workspace.forceActiveFocus()
                        if (mouse.button === Qt.MiddleButton || window.spacePressed) {
                            isPanning = true
                            lastPos = Qt.point(mouse.x, mouse.y)
                        }
                    }

                    onPositionChanged: function(mouse) {
                        if (isPanning) {
                            var dx = mouse.x - lastPos.x
                            var dy = mouse.y - lastPos.y
                            lastPos = Qt.point(mouse.x, mouse.y)
                            canvasItem.panBy(dx, dy)
                        }
                    }

                    onReleased: function(mouse) {
                        if (isPanning) {
                            isPanning = false
                        }
                    }

                    onCanceled: {
                        isPanning = false
                    }

                    onWheel: function(wheel) {
                        if (wheel.angleDelta.y !== 0) {
                            var factor = Math.pow(1.25, wheel.angleDelta.y / 120.0)
                            canvasItem.setZoomAnchored(canvasItem.zoom * factor, wheel.x, wheel.y)
                        }
                        wheel.accepted = true
                    }
                }

                Rectangle {
                    id: canvasDropShadow
                    visible: canvasItem.showCanvas
                    x: canvasItem.panX + 2
                    y: canvasItem.panY + 2
                    width: canvasItem.canvasWidth * canvasItem.zoom + 4
                    height: canvasItem.canvasHeight * canvasItem.zoom + 4
                    color: "#25000000"
                    radius: 2
                    z: 1
                }

                Item {
                    id: canvasContainer
                    objectName: "canvasContainer"
                    visible: canvasItem.showCanvas
                    x: canvasItem.panX
                    y: canvasItem.panY
                    width: canvasItem.canvasWidth
                    height: canvasItem.canvasHeight
                    scale: canvasItem.zoom
                    smooth: false
                    antialiasing: false
                    transformOrigin: Item.TopLeft
                    z: 2

                    Rectangle {
                        anchors.fill: parent
                        color: canvasItem.canvasTransparent ? "transparent" : "white"
                    }

                    GoldenCanvasItem {
                        id: canvasItem
                        objectName: "canvasItem"
                        anchors.fill: parent
                        viewportWidth: workspace.width
                        viewportHeight: workspace.height
                        smooth: false
                        antialiasing: false

                        MouseArea {
                            id: canvasMouseArea
                            objectName: "canvasMouseArea"
                            anchors.fill: parent
                            preventStealing: true
                            hoverEnabled: true
                            acceptedButtons: Qt.LeftButton | Qt.MiddleButton | Qt.RightButton

                            function isBrushLikeTool(t) {
                                return t === GoldenCanvasItem.BrushTool ||
                                       (t >= GoldenCanvasItem.MarkerTool && t <= GoldenCanvasItem.SprayCanTool)
                            }

                            cursorShape: {
                                if (window.spacePressed) return isPanning ? Qt.ClosedHandCursor : Qt.OpenHandCursor
                                if (canvasItem.currentTool === GoldenCanvasItem.EyeDropperTool) return Qt.CrossCursor
                                if (canvasItem.activeLayerHidden) return Qt.ForbiddenCursor
                                return Qt.ArrowCursor
                            }

                            property point lastPanPos: Qt.point(0, 0)
                            property bool isPanning: false
                            property bool isRightErasing: false
                            property bool isLeftStroking: false

                            onPressed: function(mouse) {
                                workspace.forceActiveFocus()
                                historyPlaybackTimer.stop()
                                if (mouse.button === Qt.MiddleButton || window.spacePressed) {
                                    isPanning = true
                                    lastPanPos = canvasMouseArea.mapToItem(workspace, mouse.x, mouse.y)
                                    return
                                }
                                if (mouse.button === Qt.RightButton) {
                                    if (isBrushLikeTool(canvasItem.currentTool) || canvasItem.currentTool === GoldenCanvasItem.EraserTool) {
                                        if (mouse.modifiers & Qt.ShiftModifier) {
                                            isRightErasing = false
                                            canvasItem.eraseLineFromLast(Math.floor(mouse.x), Math.floor(mouse.y))
                                        } else {
                                            isRightErasing = true
                                            canvasItem.startRightErase(Math.floor(mouse.x), Math.floor(mouse.y))
                                        }
                                    }
                                    return
                                }
                                if (mouse.button === Qt.LeftButton) {
                                    if (mouse.modifiers & Qt.AltModifier) {
                                        isLeftStroking = false
                                        canvasItem.quickEyedropper(Math.floor(mouse.x), Math.floor(mouse.y))
                                        return
                                    }
                                    if ((mouse.modifiers & Qt.ShiftModifier) && isBrushLikeTool(canvasItem.currentTool)) {
                                        isLeftStroking = false
                                        canvasItem.strokeLineFromLast(Math.floor(mouse.x), Math.floor(mouse.y))
                                        return
                                    }
                                    isLeftStroking = true
                                    canvasItem.startStroke(Math.floor(mouse.x), Math.floor(mouse.y))
                                }
                            }

                            onPositionChanged: function(mouse) {
                                canvasItem.shiftPressed = (mouse.modifiers & Qt.ShiftModifier) !== 0
                                canvasItem.updateHoverPixel(Math.floor(mouse.x), Math.floor(mouse.y))
                                if (isPanning) {
                                    var p = canvasMouseArea.mapToItem(workspace, mouse.x, mouse.y)
                                    var dx = p.x - lastPanPos.x
                                    var dy = p.y - lastPanPos.y
                                    lastPanPos = p
                                    canvasItem.panBy(dx, dy)
                                    return
                                }
                                if (isRightErasing && (mouse.buttons & Qt.RightButton)) {
                                    canvasItem.continueRightErase(Math.floor(mouse.x), Math.floor(mouse.y))
                                    return
                                }
                                if (isLeftStroking && (mouse.buttons & Qt.LeftButton)) {
                                    canvasItem.continueStroke(Math.floor(mouse.x), Math.floor(mouse.y))
                                }
                            }

                            onReleased: function(mouse) {
                                if (isPanning && (mouse.button === Qt.MiddleButton || mouse.button === Qt.LeftButton)) {
                                    isPanning = false
                                }
                                if (mouse.button === Qt.RightButton && isRightErasing) {
                                    isRightErasing = false
                                    canvasItem.endRightErase()
                                }
                                if (mouse.button === Qt.LeftButton && isLeftStroking) {
                                    isLeftStroking = false
                                    canvasItem.endStroke()
                                }
                            }

                            onCanceled: {
                                isPanning = false
                                if (isRightErasing) {
                                    isRightErasing = false
                                    canvasItem.endRightErase()
                                }
                                if (isLeftStroking) {
                                    isLeftStroking = false
                                    canvasItem.endStroke()
                                }
                            }

                            onExited: canvasItem.clearHoverPixel()

                            onWheel: function(wheel) {
                                if (wheel.angleDelta.y !== 0) {
                                    var factor = Math.pow(1.25, wheel.angleDelta.y / 120.0)
                                    var p = canvasMouseArea.mapToItem(workspace, wheel.x, wheel.y)
                                    canvasItem.setZoomAnchored(canvasItem.zoom * factor, p.x, p.y)
                                }
                                wheel.accepted = true
                            }
                        }
                    }
                }

                Rectangle {
                    id: canvasBorderFrame
                    visible: canvasItem.showCanvas
                    x: canvasItem.panX
                    y: canvasItem.panY
                    width: canvasItem.canvasWidth * canvasItem.zoom
                    height: canvasItem.canvasHeight * canvasItem.zoom
                    color: "transparent"
                    border.color: theme.canvasBorder
                    border.width: 1
                    z: 4
                }

                Item {
                    id: screenOverlaysLayer
                    objectName: "screenOverlaysLayer"
                    anchors.fill: parent
                    z: 6

                    Rectangle {
                        id: textBoxOverlay
                        objectName: "textBoxOverlay"
                        visible: canvasItem.textBoxActive && canvasItem.showCanvas
                        x: canvasItem.panX + canvasItem.textBoxRect.x * canvasItem.zoom
                        y: canvasItem.panY + canvasItem.textBoxRect.y * canvasItem.zoom
                        width: canvasItem.textBoxRect.width * canvasItem.zoom
                        height: canvasItem.textBoxRect.height * canvasItem.zoom
                        color: canvasItem.textOpaqueBackground ? canvasItem.textBackgroundColor : "transparent"
                        rotation: canvasItem.textRotation
                        transformOrigin: Item.Center

                        Rectangle {
                            id: textBoxDragHandle
                            objectName: "textBoxDragHandle"
                            height: 16
                            width: Math.max(40, parent.width)
                            anchors.left: parent.left
                            anchors.bottom: parent.top
                            anchors.bottomMargin: 2
                            radius: 3
                            color: "#0067B8"

                            Row {
                                anchors.centerIn: parent
                                spacing: 4
                                Repeater {
                                    model: 3
                                    Rectangle {
                                        width: 4
                                        height: 4
                                        radius: 2
                                        color: "#FFFFFF"
                                    }
                                }
                            }

                            MouseArea {
                                anchors.fill: parent
                                preventStealing: true
                                cursorShape: Qt.SizeAllCursor
                                property real startMouseX: 0
                                property real startMouseY: 0
                                property rect startRect: Qt.rect(0, 0, 1, 1)

                                onPressed: function(mouse) {
                                    var p = mapToItem(canvasItem, mouse.x, mouse.y)
                                    startMouseX = p.x
                                    startMouseY = p.y
                                    startRect = canvasItem.textBoxRect
                                }

                                onPositionChanged: function(mouse) {
                                    if (pressed) {
                                        var p = mapToItem(canvasItem, mouse.x, mouse.y)
                                        var dx = Math.round(p.x - startMouseX)
                                        var dy = Math.round(p.y - startMouseY)
                                        canvasItem.moveTextBox(startRect.x + dx, startRect.y + dy)
                                    }
                                }
                            }
                        }

                        Rectangle {
                            width: 2
                            height: 16
                            color: "#0067B8"
                            anchors.horizontalCenter: parent.horizontalCenter
                            anchors.bottom: textBoxDragHandle.top
                        }

                        Rectangle {
                            id: textRotateHandle
                            objectName: "textRotateHandle"
                            width: 16
                            height: 16
                            radius: 8
                            color: "#0067B8"
                            border.color: "#FFFFFF"
                            border.width: 2
                            anchors.horizontalCenter: parent.horizontalCenter
                            anchors.bottom: textBoxDragHandle.top
                            anchors.bottomMargin: 14

                            MouseArea {
                                anchors.fill: parent
                                anchors.margins: -6
                                preventStealing: true
                                cursorShape: pressed ? Qt.ClosedHandCursor : Qt.PointingHandCursor

                                onPositionChanged: function(mouse) {
                                    if (!pressed) return
                                    var p = mapToItem(canvasItem, mouse.x, mouse.y)
                                    var cx = canvasItem.textBoxRect.x + canvasItem.textBoxRect.width * 0.5
                                    var cy = canvasItem.textBoxRect.y + canvasItem.textBoxRect.height * 0.5
                                    var deg = Math.atan2(p.y - cy, p.x - cx) * 180.0 / Math.PI + 90.0
                                    if (mouse.modifiers & Qt.ShiftModifier) {
                                        deg = Math.round(deg / 15.0) * 15.0
                                    }
                                    canvasItem.textRotation = deg
                                }
                            }
                        }

                        Canvas {
                            id: textBoxDashBorder
                            anchors.fill: parent
                            onWidthChanged: requestPaint()
                            onHeightChanged: requestPaint()
                            onPaint: {
                                var ctx = getContext("2d")
                                ctx.clearRect(0, 0, width, height)
                                ctx.strokeStyle = "#0067B8"
                                ctx.lineWidth = 1
                                ctx.setLineDash([4, 3])
                                ctx.strokeRect(0.5, 0.5, Math.max(1, width - 1), Math.max(1, height - 1))
                            }
                        }

                        Item {
                            id: textBoxContentScale
                            width: canvasItem.textBoxRect.width
                            height: canvasItem.textBoxRect.height
                            scale: canvasItem.zoom
                            transformOrigin: Item.TopLeft

                            TextEdit {
                                id: textBoxInput
                                objectName: "textBoxInput"
                                anchors.fill: parent
                                anchors.margins: 4
                                font.family: canvasItem.textFontFamily
                                font.pixelSize: canvasItem.textFontPixelSize
                                font.bold: canvasItem.textBold
                                font.italic: canvasItem.textItalic
                                font.underline: canvasItem.textUnderline
                                font.strikeout: canvasItem.textStrike
                                horizontalAlignment: canvasItem.textAlignment === 1 ? TextEdit.AlignHCenter : (canvasItem.textAlignment === 2 ? TextEdit.AlignRight : TextEdit.AlignLeft)
                                wrapMode: TextEdit.Wrap
                                color: canvasItem.activeColor
                                selectByMouse: true
                                onTextChanged: {
                                    if (canvasItem.textContent !== text) {
                                        canvasItem.textContent = text
                                    }
                                }
                                Keys.onEscapePressed: {
                                    if (!window.hasOpenModal) {
                                        canvasItem.cancelTextBox()
                                    }
                                }

                                Connections {
                                    target: canvasItem
                                    function onTextBoxChanged() {
                                        if (canvasItem.textBoxActive) {
                                            if (textBoxInput.text !== canvasItem.textContent) {
                                                textBoxInput.text = canvasItem.textContent
                                            }
                                            textBoxInput.forceActiveFocus()
                                        } else {
                                            textBoxInput.text = ""
                                            textBoxInput.focus = false
                                            workspace.forceActiveFocus()
                                        }
                                    }
                                }
                            }
                        }

                        Rectangle {
                            id: textBoxResizeHandle
                            objectName: "textBoxResizeHandle"
                            width: 10
                            height: 18
                            anchors.right: parent.right
                            anchors.rightMargin: -5
                            anchors.verticalCenter: parent.verticalCenter
                            color: "#0067B8"
                            border.color: "#FFFFFF"
                            border.width: 1

                            MouseArea {
                                anchors.fill: parent
                                anchors.margins: -4
                                preventStealing: true
                                cursorShape: Qt.SizeHorCursor
                                property real dragStartX: 0
                                property real dragStartY: 0
                                property int startW: 0

                                onPressed: function(mouse) {
                                    var p = mapToItem(canvasItem, mouse.x, mouse.y)
                                    dragStartX = p.x
                                    dragStartY = p.y
                                    startW = canvasItem.textBoxRect.width
                                }

                                onPositionChanged: function(mouse) {
                                    if (pressed) {
                                        var p = mapToItem(canvasItem, mouse.x, mouse.y)
                                        var rad = canvasItem.textRotation * Math.PI / 180.0
                                        var localDx = (p.x - dragStartX) * Math.cos(rad) + (p.y - dragStartY) * Math.sin(rad)
                                        var newW = Math.max(24, Math.round(startW + localDx))
                                        canvasItem.resizeTextBoxFromRightEdge(newW)
                                    }
                                }
                            }
                        }
                    }

                    Row {
                        id: textActionsRow
                        objectName: "textActionsRow"
                        visible: canvasItem.textBoxActive && canvasItem.showCanvas
                        spacing: 4
                        readonly property rect bounds: workspace.rotatedBounds(canvasItem.textBoxRect, canvasItem.textRotation)
                        x: Math.min(Math.max(8, parent.width - width - 8), Math.max(8, bounds.x + bounds.width + 8))
                        y: Math.min(Math.max(8, parent.height - height - 8), Math.max(8, bounds.y))

                        FluentButton {
                            id: btnTextCancel
                            objectName: "btnTextCancel"
                            text: "\ue4f6"
                            font.family: phosphorFont.name
                            font.pixelSize: 16
                            padding: 0
                            width: 32
                            height: 32
                            ToolTip.visible: hovered
                            ToolTip.text: i18n.t("common.cancel")
                            onClicked: canvasItem.cancelTextBox()
                        }

                        FluentButton {
                            id: btnTextCommit
                            objectName: "btnTextCommit"
                            text: "\ue182"
                            font.family: phosphorFont.name
                            font.pixelSize: 16
                            padding: 0
                            width: 32
                            height: 32
                            highlighted: true
                            ToolTip.visible: hovered
                            ToolTip.text: i18n.t("common.confirm")
                            onClicked: canvasItem.commitTextBox()
                        }
                    }

                    Item {
                        id: cropOverlay
                        objectName: "cropOverlay"
                        visible: canvasItem.cropActive && canvasItem.showCanvas
                        x: canvasItem.panX
                        y: canvasItem.panY
                        width: canvasItem.canvasWidth * canvasItem.zoom
                        height: canvasItem.canvasHeight * canvasItem.zoom

                        readonly property real cropX: canvasItem.cropRect.x * canvasItem.zoom
                        readonly property real cropY: canvasItem.cropRect.y * canvasItem.zoom
                        readonly property real cropW: canvasItem.cropRect.width * canvasItem.zoom
                        readonly property real cropH: canvasItem.cropRect.height * canvasItem.zoom

                        Rectangle {
                            id: cropMaskTop
                            objectName: "cropMaskTop"
                            x: 0
                            y: 0
                            width: parent.width
                            height: Math.max(0, cropOverlay.cropY)
                            color: "#80000000"
                        }

                        Rectangle {
                            id: cropMaskBottom
                            objectName: "cropMaskBottom"
                            x: 0
                            y: cropOverlay.cropY + cropOverlay.cropH
                            width: parent.width
                            height: Math.max(0, parent.height - (cropOverlay.cropY + cropOverlay.cropH))
                            color: "#80000000"
                        }

                        Rectangle {
                            id: cropMaskLeft
                            objectName: "cropMaskLeft"
                            x: 0
                            y: cropOverlay.cropY
                            width: Math.max(0, cropOverlay.cropX)
                            height: cropOverlay.cropH
                            color: "#80000000"
                        }

                        Rectangle {
                            id: cropMaskRight
                            objectName: "cropMaskRight"
                            x: cropOverlay.cropX + cropOverlay.cropW
                            y: cropOverlay.cropY
                            width: Math.max(0, parent.width - (cropOverlay.cropX + cropOverlay.cropW))
                            height: cropOverlay.cropH
                            color: "#80000000"
                        }

                        Rectangle {
                            id: cropFrame
                            objectName: "cropFrame"
                            x: cropOverlay.cropX
                            y: cropOverlay.cropY
                            width: cropOverlay.cropW
                            height: cropOverlay.cropH
                            color: "transparent"
                            border.color: "#0078D7"
                            border.width: 2

                            MouseArea {
                                id: cropMoveArea
                                objectName: "cropMoveArea"
                                anchors.fill: parent
                                anchors.margins: 6
                                preventStealing: true
                                cursorShape: Qt.SizeAllCursor
                                property real startMouseX: 0
                                property real startMouseY: 0
                                property rect startRect: Qt.rect(0, 0, 1, 1)

                                onPressed: function(mouse) {
                                    var p = mapToItem(canvasItem, mouse.x, mouse.y)
                                    startMouseX = p.x
                                    startMouseY = p.y
                                    startRect = canvasItem.cropRect
                                }

                                onPositionChanged: function(mouse) {
                                    if (pressed) {
                                        var p = mapToItem(canvasItem, mouse.x, mouse.y)
                                        var dx = Math.round(p.x - startMouseX)
                                        var dy = Math.round(p.y - startMouseY)
                                        var nx = Math.max(0, Math.min(canvasItem.canvasWidth - startRect.width, startRect.x + dx))
                                        var ny = Math.max(0, Math.min(canvasItem.canvasHeight - startRect.height, startRect.y + dy))
                                        canvasItem.setCropRect(nx, ny, startRect.width, startRect.height)
                                    }
                                }
                            }

                            component CropHandle : Rectangle {
                                property int modeX: 0
                                property int modeY: 0
                                width: 10
                                height: 10
                                color: "#FFFFFF"
                                border.color: "#0078D7"
                                border.width: 2

                                MouseArea {
                                    anchors.fill: parent
                                    anchors.margins: -4
                                    preventStealing: true
                                    cursorShape: workspace.handleCursor(parent.modeX, parent.modeY)
                                    property rect startRect: Qt.rect(0, 0, 1, 1)

                                    onPressed: function(mouse) {
                                        startRect = canvasItem.cropRect
                                    }

                                    onPositionChanged: function(mouse) {
                                        if (!pressed) return
                                        var p = mapToItem(canvasItem, mouse.x, mouse.y)
                                        canvasItem.resizeCropHandle(parent.modeX, parent.modeY, Math.round(p.x), Math.round(p.y), startRect)
                                    }
                                }
                            }

                            CropHandle {
                                id: cropHandleTL
                                objectName: "cropHandleTL"
                                modeX: -1; modeY: -1
                                anchors.left: parent.left; anchors.leftMargin: -5
                                anchors.top: parent.top; anchors.topMargin: -5
                            }
                            CropHandle {
                                id: cropHandleT
                                objectName: "cropHandleT"
                                modeX: 0; modeY: -1
                                anchors.horizontalCenter: parent.horizontalCenter
                                anchors.top: parent.top; anchors.topMargin: -5
                            }
                            CropHandle {
                                id: cropHandleTR
                                objectName: "cropHandleTR"
                                modeX: 1; modeY: -1
                                anchors.right: parent.right; anchors.rightMargin: -5
                                anchors.top: parent.top; anchors.topMargin: -5
                            }
                            CropHandle {
                                id: cropHandleR
                                objectName: "cropHandleR"
                                modeX: 1; modeY: 0
                                anchors.right: parent.right; anchors.rightMargin: -5
                                anchors.verticalCenter: parent.verticalCenter
                            }
                            CropHandle {
                                id: cropHandleBR
                                objectName: "cropHandleBR"
                                modeX: 1; modeY: 1
                                anchors.right: parent.right; anchors.rightMargin: -5
                                anchors.bottom: parent.bottom; anchors.bottomMargin: -5
                            }
                            CropHandle {
                                id: cropHandleB
                                objectName: "cropHandleB"
                                modeX: 0; modeY: 1
                                anchors.horizontalCenter: parent.horizontalCenter
                                anchors.bottom: parent.bottom; anchors.bottomMargin: -5
                            }
                            CropHandle {
                                id: cropHandleBL
                                objectName: "cropHandleBL"
                                modeX: -1; modeY: 1
                                anchors.left: parent.left; anchors.leftMargin: -5
                                anchors.bottom: parent.bottom; anchors.bottomMargin: -5
                            }
                            CropHandle {
                                id: cropHandleL
                                objectName: "cropHandleL"
                                modeX: -1; modeY: 0
                                anchors.left: parent.left; anchors.leftMargin: -5
                                anchors.verticalCenter: parent.verticalCenter
                            }
                        }
                    }

                    Item {
                        id: shapeBoxOverlay
                        objectName: "shapeBoxOverlay"
                        visible: canvasItem.shapeBoxActive && canvasItem.showCanvas
                        x: canvasItem.panX + canvasItem.shapeBoxRect.x * canvasItem.zoom
                        y: canvasItem.panY + canvasItem.shapeBoxRect.y * canvasItem.zoom
                        width: canvasItem.shapeBoxRect.width * canvasItem.zoom
                        height: canvasItem.shapeBoxRect.height * canvasItem.zoom

                        rotation: canvasItem.shapeUseExplicitPoints ? 0 : canvasItem.shapeRotation
                        transformOrigin: Item.Center

                        function pivotCanvas() {
                            var pts = canvasItem.shapeControlPoints
                            if (canvasItem.shapeUseExplicitPoints && pts.length >= 2) {
                                var last = pts[pts.length - 1]
                                return Qt.point((pts[0].x + last.x) * 0.5, (pts[0].y + last.y) * 0.5)
                            }
                            return Qt.point(canvasItem.shapeBoxRect.x + canvasItem.shapeBoxRect.width * 0.5,
                                            canvasItem.shapeBoxRect.y + canvasItem.shapeBoxRect.height * 0.5)
                        }

                        transform: Rotation {
                            readonly property point pvt: shapeBoxOverlay.pivotCanvas()
                            origin.x: (pvt.x - canvasItem.shapeBoxRect.x) * canvasItem.zoom
                            origin.y: (pvt.y - canvasItem.shapeBoxRect.y) * canvasItem.zoom
                            angle: canvasItem.shapeUseExplicitPoints ? canvasItem.shapeRotation : 0
                        }

                        Rectangle {
                            anchors.fill: parent
                            color: "transparent"
                            border.color: "#0078D7"
                            border.width: 1
                        }

                        MouseArea {
                            id: shapeMoveArea
                            objectName: "shapeMoveArea"
                            anchors.fill: parent
                            anchors.margins: 6
                            preventStealing: true
                            cursorShape: Qt.SizeAllCursor
                            property real startMouseX: 0
                            property real startMouseY: 0
                            property rect startRect: Qt.rect(0, 0, 1, 1)

                            onPressed: function(mouse) {
                                var p = mapToItem(canvasItem, mouse.x, mouse.y)
                                startMouseX = p.x
                                startMouseY = p.y
                                startRect = canvasItem.shapeBoxRect
                            }

                            onPositionChanged: function(mouse) {
                                if (pressed) {
                                    var p = mapToItem(canvasItem, mouse.x, mouse.y)
                                    var dx = Math.round(p.x - startMouseX)
                                    var dy = Math.round(p.y - startMouseY)
                                    canvasItem.setShapeBoxRect(startRect.x + dx, startRect.y + dy, startRect.width, startRect.height)
                                }
                            }
                        }

                        component ShapeHandle : Rectangle {
                            property int modeX: 0
                            property int modeY: 0
                            width: 10
                            height: 10
                            color: "#FFFFFF"
                            border.color: "#0078D7"
                            border.width: 2

                            MouseArea {
                                anchors.fill: parent
                                anchors.margins: -4
                                preventStealing: true
                                cursorShape: workspace.handleCursor(parent.modeX, parent.modeY)
                                property rect startRect: Qt.rect(0, 0, 1, 1)

                                onPressed: function(mouse) {
                                    startRect = canvasItem.shapeBoxRect
                                }

                                onPositionChanged: function(mouse) {
                                    if (!pressed) return
                                    var p = mapToItem(canvasItem, mouse.x, mouse.y)
                                    var r = workspace.resizeRotatedRect(
                                        startRect, canvasItem.shapeRotation,
                                        parent.modeX, parent.modeY, p,
                                        (mouse.modifiers & Qt.ShiftModifier) !== 0,
                                        canvasItem.shapeIsOpen ? 1 : 4)
                                    canvasItem.setShapeBoxRect(r.x, r.y, r.width, r.height)
                                }
                            }
                        }

                        ShapeHandle { objectName: "shapeHandleTL"; modeX: -1; modeY: -1; anchors.left: parent.left; anchors.leftMargin: -5; anchors.top: parent.top; anchors.topMargin: -5 }
                        ShapeHandle { objectName: "shapeHandleT"; modeX: 0; modeY: -1; anchors.horizontalCenter: parent.horizontalCenter; anchors.top: parent.top; anchors.topMargin: -5 }
                        ShapeHandle { objectName: "shapeHandleTR"; modeX: 1; modeY: -1; anchors.right: parent.right; anchors.rightMargin: -5; anchors.top: parent.top; anchors.topMargin: -5 }
                        ShapeHandle { objectName: "shapeHandleR"; modeX: 1; modeY: 0; anchors.right: parent.right; anchors.rightMargin: -5; anchors.verticalCenter: parent.verticalCenter }
                        ShapeHandle { objectName: "shapeHandleBR"; modeX: 1; modeY: 1; anchors.right: parent.right; anchors.rightMargin: -5; anchors.bottom: parent.bottom; anchors.bottomMargin: -5 }
                        ShapeHandle { objectName: "shapeHandleB"; modeX: 0; modeY: 1; anchors.horizontalCenter: parent.horizontalCenter; anchors.bottom: parent.bottom; anchors.bottomMargin: -5 }
                        ShapeHandle { objectName: "shapeHandleBL"; modeX: -1; modeY: 1; anchors.left: parent.left; anchors.leftMargin: -5; anchors.bottom: parent.bottom; anchors.bottomMargin: -5 }
                        ShapeHandle { objectName: "shapeHandleL"; modeX: -1; modeY: 0; anchors.left: parent.left; anchors.leftMargin: -5; anchors.verticalCenter: parent.verticalCenter }

                        Rectangle {
                            width: 2
                            height: 18
                            color: "#0078D7"
                            anchors.horizontalCenter: parent.horizontalCenter
                            anchors.bottom: parent.top
                        }

                        Rectangle {
                            id: shapeRotateHandle
                            objectName: "shapeRotateHandle"
                            width: 16
                            height: 16
                            radius: 8
                            color: "#0078D7"
                            border.color: "#FFFFFF"
                            border.width: 2
                            anchors.horizontalCenter: parent.horizontalCenter
                            anchors.bottom: parent.top
                            anchors.bottomMargin: 16

                            MouseArea {
                                anchors.fill: parent
                                anchors.margins: -6
                                preventStealing: true
                                cursorShape: pressed ? Qt.ClosedHandCursor : Qt.PointingHandCursor

                                onPositionChanged: function(mouse) {
                                    if (!pressed) return
                                    var p = mapToItem(canvasItem, mouse.x, mouse.y)
                                    var pvt = shapeBoxOverlay.pivotCanvas()
                                    var deg = Math.atan2(p.y - pvt.y, p.x - pvt.x) * 180.0 / Math.PI + 90.0
                                    if (mouse.modifiers & Qt.ShiftModifier) {
                                        deg = Math.round(deg / 15.0) * 15.0
                                    }
                                    canvasItem.shapeRotation = deg
                                }
                            }
                        }
                    }

                    Row {
                        id: shapeActionsRow
                        objectName: "shapeActionsRow"
                        visible: canvasItem.shapeBoxActive && canvasItem.showCanvas
                        spacing: 4
                        readonly property rect bounds: workspace.rotatedBounds(canvasItem.shapeBoxRect, canvasItem.shapeRotation)
                        x: Math.min(Math.max(8, parent.width - width - 8), Math.max(8, bounds.x + bounds.width + 8))
                        y: Math.min(Math.max(8, parent.height - height - 8), Math.max(8, bounds.y))

                        FluentButton {
                            id: btnShapeCancel
                            objectName: "btnShapeCancel"
                            text: "\ue4f6"
                            font.family: phosphorFont.name
                            font.pixelSize: 16
                            padding: 0
                            width: 32
                            height: 32
                            ToolTip.visible: hovered
                            ToolTip.text: i18n.t("common.cancel")
                            onClicked: canvasItem.cancelActiveShape()
                        }

                        FluentButton {
                            id: btnShapeStamp
                            objectName: "btnShapeStamp"
                            text: "\uea48"
                            font.family: phosphorFont.name
                            font.pixelSize: 16
                            padding: 0
                            width: 32
                            height: 32
                            ToolTip.visible: hovered
                            ToolTip.text: i18n.t("common.stamp")
                            onClicked: canvasItem.stampActiveShape()
                        }

                        FluentButton {
                            id: btnShapeCommit
                            objectName: "btnShapeCommit"
                            text: "\ue182"
                            font.family: phosphorFont.name
                            font.pixelSize: 16
                            padding: 0
                            width: 32
                            height: 32
                            highlighted: true
                            ToolTip.visible: hovered
                            ToolTip.text: i18n.t("common.confirm")
                            onClicked: canvasItem.commitActiveShape()
                        }
                    }

                    Item {
                        id: curveControlOverlay
                        objectName: "curveControlOverlay"
                        anchors.fill: parent
                        visible: canvasItem.shapeBoxActive && canvasItem.showCanvas &&
                                 (canvasItem.shapeType === 1 || canvasItem.shapeType === 2 || canvasItem.shapeType === 17)

                        function curveCenterCanvas() {
                            return shapeBoxOverlay.pivotCanvas()
                        }

                        function canvasPointToScreen(pt) {
                            var cx = pt.x
                            var cy = pt.y
                            if (Math.abs(canvasItem.shapeRotation) > 0.001) {
                                var c = curveCenterCanvas()
                                var rad = canvasItem.shapeRotation * Math.PI / 180.0
                                var cosA = Math.cos(rad)
                                var sinA = Math.sin(rad)
                                var dx = cx - c.x
                                var dy = cy - c.y
                                cx = c.x + dx * cosA - dy * sinA
                                cy = c.y + dx * sinA + dy * cosA
                            }
                            return Qt.point(canvasItem.panX + cx * canvasItem.zoom,
                                            canvasItem.panY + cy * canvasItem.zoom)
                        }

                        function screenPointToUnrotatedCanvas(canvasPt) {
                            if (Math.abs(canvasItem.shapeRotation) <= 0.001) {
                                return canvasPt
                            }
                            var c = curveCenterCanvas()
                            var rad = -canvasItem.shapeRotation * Math.PI / 180.0
                            var cosA = Math.cos(rad)
                            var sinA = Math.sin(rad)
                            var dx = canvasPt.x - c.x
                            var dy = canvasPt.y - c.y
                            return Qt.point(c.x + dx * cosA - dy * sinA,
                                            c.y + dx * sinA + dy * cosA)
                        }

                        Canvas {
                            id: curveGuideCanvas
                            anchors.fill: parent
                            enabled: false
                            onPaint: {
                                var ctx = getContext("2d")
                                ctx.clearRect(0, 0, width, height)
                                var pts = canvasItem.shapeControlPoints
                                if (pts.length < 3) return
                                ctx.strokeStyle = "#0078D7"
                                ctx.lineWidth = 1
                                ctx.setLineDash([4, 3])
                                ctx.beginPath()
                                var s0 = curveControlOverlay.canvasPointToScreen(pts[0])
                                var s1 = curveControlOverlay.canvasPointToScreen(pts[1])
                                ctx.moveTo(s0.x, s0.y)
                                ctx.lineTo(s1.x, s1.y)
                                if (pts.length === 3) {
                                    var s2 = curveControlOverlay.canvasPointToScreen(pts[2])
                                    ctx.lineTo(s2.x, s2.y)
                                } else if (pts.length === 4) {
                                    var c2 = curveControlOverlay.canvasPointToScreen(pts[2])
                                    var c3 = curveControlOverlay.canvasPointToScreen(pts[3])
                                    ctx.moveTo(c2.x, c2.y)
                                    ctx.lineTo(c3.x, c3.y)
                                } else if (pts.length >= 5) {
                                    for (var j = 2; j < pts.length; ++j) {
                                        var sj = curveControlOverlay.canvasPointToScreen(pts[j])
                                        ctx.lineTo(sj.x, sj.y)
                                    }
                                }
                                ctx.stroke()
                            }
                            Connections {
                                target: canvasItem
                                function onShapeBoxChanged() { curveGuideCanvas.requestPaint() }
                                function onZoomChanged() { curveGuideCanvas.requestPaint() }
                                function onPanXChanged() { curveGuideCanvas.requestPaint() }
                                function onPanYChanged() { curveGuideCanvas.requestPaint() }
                            }
                        }

                        Repeater {
                            model: canvasItem.shapeControlPoints.length

                            delegate: Rectangle {
                                readonly property point ptData: (index >= 0 && index < canvasItem.shapeControlPoints.length)
                                    ? canvasItem.shapeControlPoints[index] : Qt.point(0, 0)
                                readonly property point screenPos: curveControlOverlay.canvasPointToScreen(ptData)
                                readonly property bool isControlPoint: index > 0 && index < canvasItem.shapeControlPoints.length - 1
                                objectName: "curvePointHandle_" + index
                                x: screenPos.x - width * 0.5
                                y: screenPos.y - height * 0.5
                                width: 12
                                height: 12
                                radius: 6
                                color: isControlPoint ? "#FF8C00" : "#0078D7"
                                border.color: "#FFFFFF"
                                border.width: 2

                                MouseArea {
                                    anchors.fill: parent
                                    anchors.margins: -5
                                    preventStealing: true
                                    cursorShape: Qt.CrossCursor

                                    onPositionChanged: function(mouse) {
                                        if (!pressed) return
                                        var cp = mapToItem(canvasItem, mouse.x, mouse.y)
                                        var unrot = curveControlOverlay.screenPointToUnrotatedCanvas(cp)
                                        canvasItem.setShapeControlPoint(index, unrot.x, unrot.y)
                                    }
                                }
                            }
                        }
                    }

                    Item {
                        id: stickerBoxOverlay
                        objectName: "stickerBoxOverlay"
                        visible: canvasItem.stickerBoxActive && canvasItem.showCanvas
                        x: canvasItem.panX + canvasItem.stickerBoxRect.x * canvasItem.zoom
                        y: canvasItem.panY + canvasItem.stickerBoxRect.y * canvasItem.zoom
                        width: canvasItem.stickerBoxRect.width * canvasItem.zoom
                        height: canvasItem.stickerBoxRect.height * canvasItem.zoom
                        rotation: canvasItem.stickerRotation
                        transformOrigin: Item.Center

                        Rectangle {
                            anchors.fill: parent
                            color: "transparent"
                            border.color: "#0078D7"
                            border.width: 1
                        }

                        MouseArea {
                            id: stickerMoveArea
                            objectName: "stickerMoveArea"
                            anchors.fill: parent
                            anchors.margins: 6
                            preventStealing: true
                            cursorShape: Qt.SizeAllCursor
                            property real startMouseX: 0
                            property real startMouseY: 0
                            property rect startRect: Qt.rect(0, 0, 1, 1)

                            onPressed: function(mouse) {
                                var p = mapToItem(canvasItem, mouse.x, mouse.y)
                                startMouseX = p.x
                                startMouseY = p.y
                                startRect = canvasItem.stickerBoxRect
                            }

                            onPositionChanged: function(mouse) {
                                if (pressed) {
                                    var p = mapToItem(canvasItem, mouse.x, mouse.y)
                                    var dx = Math.round(p.x - startMouseX)
                                    var dy = Math.round(p.y - startMouseY)
                                    canvasItem.setStickerBoxRect(startRect.x + dx, startRect.y + dy, startRect.width, startRect.height)
                                }
                            }
                        }

                        component StickerCornerHandle : Rectangle {
                            property int modeX: 1
                            property int modeY: 1
                            width: 10
                            height: 10
                            color: "#FFFFFF"
                            border.color: "#0078D7"
                            border.width: 2

                            MouseArea {
                                anchors.fill: parent
                                anchors.margins: -4
                                preventStealing: true
                                cursorShape: workspace.handleCursor(parent.modeX, parent.modeY)
                                property rect startRect: Qt.rect(0, 0, 1, 1)

                                onPressed: function(mouse) {
                                    startRect = canvasItem.stickerBoxRect
                                }

                                onPositionChanged: function(mouse) {
                                    if (!pressed) return
                                    var p = mapToItem(canvasItem, mouse.x, mouse.y)
                                    var r = workspace.resizeRotatedRect(
                                        startRect, canvasItem.stickerRotation,
                                        parent.modeX, parent.modeY, p,
                                        (mouse.modifiers & Qt.ShiftModifier) !== 0, 4)
                                    canvasItem.setStickerBoxRect(r.x, r.y, r.width, r.height)
                                }
                            }
                        }

                        StickerCornerHandle { objectName: "stickerHandleTL"; modeX: -1; modeY: -1; anchors.left: parent.left; anchors.leftMargin: -5; anchors.top: parent.top; anchors.topMargin: -5 }
                        StickerCornerHandle { objectName: "stickerHandleTR"; modeX: 1; modeY: -1; anchors.right: parent.right; anchors.rightMargin: -5; anchors.top: parent.top; anchors.topMargin: -5 }
                        StickerCornerHandle { objectName: "stickerHandleBR"; modeX: 1; modeY: 1; anchors.right: parent.right; anchors.rightMargin: -5; anchors.bottom: parent.bottom; anchors.bottomMargin: -5 }
                        StickerCornerHandle { objectName: "stickerHandleBL"; modeX: -1; modeY: 1; anchors.left: parent.left; anchors.leftMargin: -5; anchors.bottom: parent.bottom; anchors.bottomMargin: -5 }

                        Rectangle {
                            width: 2
                            height: 18
                            color: "#0078D7"
                            anchors.horizontalCenter: parent.horizontalCenter
                            anchors.bottom: parent.top
                        }

                        Rectangle {
                            id: stickerRotateHandle
                            objectName: "stickerRotateHandle"
                            width: 16
                            height: 16
                            radius: 8
                            color: "#0078D7"
                            border.color: "#FFFFFF"
                            border.width: 2
                            anchors.horizontalCenter: parent.horizontalCenter
                            anchors.bottom: parent.top
                            anchors.bottomMargin: 16

                            MouseArea {
                                anchors.fill: parent
                                anchors.margins: -6
                                preventStealing: true
                                cursorShape: pressed ? Qt.ClosedHandCursor : Qt.PointingHandCursor

                                onPositionChanged: function(mouse) {
                                    if (!pressed) return
                                    var p = mapToItem(canvasItem, mouse.x, mouse.y)
                                    var cx = canvasItem.stickerBoxRect.x + canvasItem.stickerBoxRect.width * 0.5
                                    var cy = canvasItem.stickerBoxRect.y + canvasItem.stickerBoxRect.height * 0.5
                                    var deg = Math.atan2(p.y - cy, p.x - cx) * 180.0 / Math.PI + 90.0
                                    if (mouse.modifiers & Qt.ShiftModifier) {
                                        deg = Math.round(deg / 15.0) * 15.0
                                    }
                                    canvasItem.stickerRotation = deg
                                }
                            }
                        }
                    }

                    Row {
                        id: stickerActionsRow
                        objectName: "stickerActionsRow"
                        visible: canvasItem.stickerBoxActive && canvasItem.showCanvas
                        spacing: 4
                        readonly property rect bounds: workspace.rotatedBounds(canvasItem.stickerBoxRect, canvasItem.stickerRotation)
                        x: Math.min(Math.max(8, parent.width - width - 8), Math.max(8, bounds.x + bounds.width + 8))
                        y: Math.min(Math.max(8, parent.height - height - 8), Math.max(8, bounds.y))

                        FluentButton {
                            id: btnStickerCancel
                            objectName: "btnStickerCancel"
                            text: "\ue4f6"
                            font.family: phosphorFont.name
                            font.pixelSize: 16
                            padding: 0
                            width: 32
                            height: 32
                            ToolTip.visible: hovered
                            ToolTip.text: i18n.t("common.cancel")
                            onClicked: canvasItem.cancelActiveSticker()
                        }

                        FluentButton {
                            id: btnStickerStamp
                            objectName: "btnStickerStamp"
                            text: "\uea48"
                            font.family: phosphorFont.name
                            font.pixelSize: 16
                            padding: 0
                            width: 32
                            height: 32
                            ToolTip.visible: hovered
                            ToolTip.text: i18n.t("common.stamp")
                            onClicked: canvasItem.stampActiveSticker()
                        }

                        FluentButton {
                            id: btnStickerCommit
                            objectName: "btnStickerCommit"
                            text: "\ue182"
                            font.family: phosphorFont.name
                            font.pixelSize: 16
                            padding: 0
                            width: 32
                            height: 32
                            highlighted: true
                            ToolTip.visible: hovered
                            ToolTip.text: i18n.t("common.confirm")
                            onClicked: canvasItem.commitActiveSticker()
                        }
                    }

                    Item {
                        id: selectionBoxOverlay
                        objectName: "selectionBoxOverlay"
                        visible: canvasItem.hasSelection && canvasItem.showCanvas && !canvasItem.cropActive &&
                                 (canvasItem.currentTool === GoldenCanvasItem.SelectTool ||
                                  canvasItem.currentTool === GoldenCanvasItem.LassoTool ||
                                  canvasItem.hasFloatingSelection)
                        x: canvasItem.panX + canvasItem.selectionRect.x * canvasItem.zoom
                        y: canvasItem.panY + canvasItem.selectionRect.y * canvasItem.zoom
                        width: canvasItem.selectionRect.width * canvasItem.zoom
                        height: canvasItem.selectionRect.height * canvasItem.zoom
                        rotation: canvasItem.selectionRotation
                        transformOrigin: Item.Center

                        component SelectionHandle : Rectangle {
                            property int modeX: 0
                            property int modeY: 0
                            width: 10
                            height: 10
                            color: "#FFFFFF"
                            border.color: "#0067B8"
                            border.width: 2

                            MouseArea {
                                anchors.fill: parent
                                anchors.margins: -4
                                preventStealing: true
                                cursorShape: workspace.handleCursor(parent.modeX, parent.modeY)
                                property rect startRect: Qt.rect(0, 0, 1, 1)

                                onPressed: function(mouse) {
                                    startRect = canvasItem.selectionRect
                                }

                                onPositionChanged: function(mouse) {
                                    if (!pressed) return
                                    var p = mapToItem(canvasItem, mouse.x, mouse.y)
                                    var r = workspace.resizeRotatedRect(
                                        startRect, canvasItem.selectionRotation,
                                        parent.modeX, parent.modeY, p,
                                        (mouse.modifiers & Qt.ShiftModifier) !== 0, 2)
                                    canvasItem.setSelectionTransformRect(r.x, r.y, r.width, r.height)
                                }
                            }
                        }

                        SelectionHandle { objectName: "selectionHandleTL"; modeX: -1; modeY: -1; anchors.left: parent.left; anchors.leftMargin: -5; anchors.top: parent.top; anchors.topMargin: -5 }
                        SelectionHandle { objectName: "selectionHandleT"; modeX: 0; modeY: -1; anchors.horizontalCenter: parent.horizontalCenter; anchors.top: parent.top; anchors.topMargin: -5 }
                        SelectionHandle { objectName: "selectionHandleTR"; modeX: 1; modeY: -1; anchors.right: parent.right; anchors.rightMargin: -5; anchors.top: parent.top; anchors.topMargin: -5 }
                        SelectionHandle { objectName: "selectionHandleR"; modeX: 1; modeY: 0; anchors.right: parent.right; anchors.rightMargin: -5; anchors.verticalCenter: parent.verticalCenter }
                        SelectionHandle { objectName: "selectionHandleBR"; modeX: 1; modeY: 1; anchors.right: parent.right; anchors.rightMargin: -5; anchors.bottom: parent.bottom; anchors.bottomMargin: -5 }
                        SelectionHandle { objectName: "selectionHandleB"; modeX: 0; modeY: 1; anchors.horizontalCenter: parent.horizontalCenter; anchors.bottom: parent.bottom; anchors.bottomMargin: -5 }
                        SelectionHandle { objectName: "selectionHandleBL"; modeX: -1; modeY: 1; anchors.left: parent.left; anchors.leftMargin: -5; anchors.bottom: parent.bottom; anchors.bottomMargin: -5 }
                        SelectionHandle { objectName: "selectionHandleL"; modeX: -1; modeY: 0; anchors.left: parent.left; anchors.leftMargin: -5; anchors.verticalCenter: parent.verticalCenter }

                        Rectangle {
                            width: 2
                            height: 18
                            color: "#0067B8"
                            anchors.horizontalCenter: parent.horizontalCenter
                            anchors.bottom: parent.top
                        }

                        Rectangle {
                            id: selectionRotateHandle
                            objectName: "selectionRotateHandle"
                            width: 16
                            height: 16
                            radius: 8
                            color: "#0067B8"
                            border.color: "#FFFFFF"
                            border.width: 2
                            anchors.horizontalCenter: parent.horizontalCenter
                            anchors.bottom: parent.top
                            anchors.bottomMargin: 16

                            MouseArea {
                                anchors.fill: parent
                                anchors.margins: -6
                                preventStealing: true
                                cursorShape: pressed ? Qt.ClosedHandCursor : Qt.PointingHandCursor

                                onPositionChanged: function(mouse) {
                                    if (!pressed) return
                                    var p = mapToItem(canvasItem, mouse.x, mouse.y)
                                    var cx = canvasItem.selectionRect.x + canvasItem.selectionRect.width * 0.5
                                    var cy = canvasItem.selectionRect.y + canvasItem.selectionRect.height * 0.5
                                    var deg = Math.atan2(p.y - cy, p.x - cx) * 180.0 / Math.PI + 90.0
                                    if (mouse.modifiers & Qt.ShiftModifier) {
                                        deg = Math.round(deg / 15.0) * 15.0
                                    }
                                    canvasItem.selectionRotation = deg
                                }
                            }
                        }
                    }

                    Item {
                        id: canvasResizeHandlesOverlay
                        objectName: "canvasResizeHandlesOverlay"
                        visible: window.activeTab === 1 && !canvasItem.cropActive && !window.showSelectionPanel && canvasItem.showCanvas
                        property bool dragging: false
                        property int previewX: 0
                        property int previewY: 0
                        property int previewW: canvasItem.canvasWidth
                        property int previewH: canvasItem.canvasHeight

                        x: canvasItem.panX + (dragging ? previewX * canvasItem.zoom : 0)
                        y: canvasItem.panY + (dragging ? previewY * canvasItem.zoom : 0)
                        width: (dragging ? previewW : canvasItem.canvasWidth) * canvasItem.zoom
                        height: (dragging ? previewH : canvasItem.canvasHeight) * canvasItem.zoom

                        Rectangle {
                            id: canvasResizeFrame
                            anchors.fill: parent
                            color: "transparent"
                            border.color: "#0067B8"
                            border.width: canvasResizeHandlesOverlay.dragging ? 2 : 1
                        }

                        Rectangle {
                            visible: canvasResizeHandlesOverlay.dragging
                            anchors.horizontalCenter: parent.horizontalCenter
                            anchors.bottom: parent.top
                            anchors.bottomMargin: 8
                            height: 24
                            width: lblCanvasResizePreview.implicitWidth + 14
                            radius: 4
                            color: "#0067B8"

                            Text {
                                id: lblCanvasResizePreview
                                anchors.centerIn: parent
                                text: canvasResizeHandlesOverlay.previewW + " × " + canvasResizeHandlesOverlay.previewH + " px"
                                font.pixelSize: 11
                                font.bold: true
                                color: "#FFFFFF"
                            }
                        }

                        component CanvasEdgeHandle : Rectangle {
                            property int modeX: 0
                            property int modeY: 0
                            width: 10
                            height: 10
                            color: "#FFFFFF"
                            border.color: "#0067B8"
                            border.width: 2

                            MouseArea {
                                anchors.fill: parent
                                anchors.margins: -5
                                preventStealing: true
                                cursorShape: workspace.handleCursor(parent.modeX, parent.modeY)
                                property int startW: 1
                                property int startH: 1

                                onPressed: function(mouse) {
                                    startW = canvasItem.canvasWidth
                                    startH = canvasItem.canvasHeight
                                    canvasResizeHandlesOverlay.previewX = 0
                                    canvasResizeHandlesOverlay.previewY = 0
                                    canvasResizeHandlesOverlay.previewW = startW
                                    canvasResizeHandlesOverlay.previewH = startH
                                    canvasResizeHandlesOverlay.dragging = true
                                }

                                onPositionChanged: function(mouse) {
                                    if (!pressed) return
                                    var p = mapToItem(canvasItem, mouse.x, mouse.y)
                                    var left = (parent.modeX === -1) ? Math.min(startW - 1, Math.round(p.x)) : 0
                                    var right = (parent.modeX === 1) ? Math.max(1, Math.round(p.x)) : startW
                                    var top = (parent.modeY === -1) ? Math.min(startH - 1, Math.round(p.y)) : 0
                                    var bottom = (parent.modeY === 1) ? Math.max(1, Math.round(p.y)) : startH
                                    var nw = Math.max(1, right - left)
                                    var nh = Math.max(1, bottom - top)
                                    var keepRatio = window.canvasLockRatio || ((mouse.modifiers & Qt.ShiftModifier) !== 0)
                                    if (keepRatio && startH > 0) {
                                        var ratio = startW / startH
                                        if (parent.modeX !== 0 && parent.modeY !== 0) {
                                            nh = Math.max(1, Math.round(nw / ratio))
                                            if (parent.modeY === -1) {
                                                top = bottom - nh
                                            }
                                        } else if (parent.modeX !== 0) {
                                            nh = Math.max(1, Math.round(nw / ratio))
                                            top = Math.round((startH - nh) * 0.5)
                                        } else if (parent.modeY !== 0) {
                                            nw = Math.max(1, Math.round(nh * ratio))
                                            left = Math.round((startW - nw) * 0.5)
                                        }
                                    }
                                    canvasResizeHandlesOverlay.previewX = left
                                    canvasResizeHandlesOverlay.previewY = top
                                    canvasResizeHandlesOverlay.previewW = nw
                                    canvasResizeHandlesOverlay.previewH = nh
                                }

                                onReleased: function(mouse) {
                                    if (!canvasResizeHandlesOverlay.dragging) return
                                    var px = canvasResizeHandlesOverlay.previewX
                                    var py = canvasResizeHandlesOverlay.previewY
                                    var nw = canvasResizeHandlesOverlay.previewW
                                    var nh = canvasResizeHandlesOverlay.previewH
                                    canvasResizeHandlesOverlay.dragging = false
                                    if (nw !== startW || nh !== startH || px !== 0 || py !== 0) {
                                        var resample = window.canvasResampleImage
                                        var ok = canvasItem.resizeOrResampleCanvasWithOffset(nw, nh, resample, -px, -py)
                                        if (ok && (px !== 0 || py !== 0)) {
                                            canvasItem.panBy(px * canvasItem.zoom, py * canvasItem.zoom)
                                        }
                                    }
                                }

                                onCanceled: {
                                    canvasResizeHandlesOverlay.dragging = false
                                }
                            }
                        }

                        CanvasEdgeHandle { objectName: "canvasHandleTL"; modeX: -1; modeY: -1; anchors.left: parent.left; anchors.leftMargin: -5; anchors.top: parent.top; anchors.topMargin: -5 }
                        CanvasEdgeHandle { objectName: "canvasHandleT"; modeX: 0; modeY: -1; anchors.horizontalCenter: parent.horizontalCenter; anchors.top: parent.top; anchors.topMargin: -5 }
                        CanvasEdgeHandle { objectName: "canvasHandleTR"; modeX: 1; modeY: -1; anchors.right: parent.right; anchors.rightMargin: -5; anchors.top: parent.top; anchors.topMargin: -5 }
                        CanvasEdgeHandle { objectName: "canvasHandleR"; modeX: 1; modeY: 0; anchors.right: parent.right; anchors.rightMargin: -5; anchors.verticalCenter: parent.verticalCenter }
                        CanvasEdgeHandle { objectName: "canvasHandleBR"; modeX: 1; modeY: 1; anchors.right: parent.right; anchors.rightMargin: -5; anchors.bottom: parent.bottom; anchors.bottomMargin: -5 }
                        CanvasEdgeHandle { objectName: "canvasHandleB"; modeX: 0; modeY: 1; anchors.horizontalCenter: parent.horizontalCenter; anchors.bottom: parent.bottom; anchors.bottomMargin: -5 }
                        CanvasEdgeHandle { objectName: "canvasHandleBL"; modeX: -1; modeY: 1; anchors.left: parent.left; anchors.leftMargin: -5; anchors.bottom: parent.bottom; anchors.bottomMargin: -5 }
                        CanvasEdgeHandle { objectName: "canvasHandleL"; modeX: -1; modeY: 0; anchors.left: parent.left; anchors.leftMargin: -5; anchors.verticalCenter: parent.verticalCenter }
                    }
                }

                GoldenViewportOverlay {
                    id: viewportOverlay
                    objectName: "viewportOverlay"
                    anchors.fill: parent
                    z: 5
                    enabled: false
                    canvas: canvasItem
                }

                HiddenLayerBanner {}

                ScrollBar {
                    id: vScrollBar
                    objectName: "workspaceVScrollBar"
                    z: 10
                    hoverEnabled: true
                    active: true
                    orientation: Qt.Vertical
                    width: 12
                    policy: ScrollBar.AsNeeded
                    anchors.top: parent.top
                    anchors.right: parent.right
                    anchors.bottom: parent.bottom
                    anchors.bottomMargin: hScrollBar.visible ? 12 : 0
                    readonly property real scaledH: canvasItem.canvasHeight * canvasItem.zoom
                    readonly property real totalH: scaledH + workspace.height
                    visible: canvasItem.showCanvas && (pressed || scaledH > workspace.height || Math.abs(canvasItem.panY - (workspace.height - scaledH) * 0.5) > 2)
                    size: Math.min(1.0, workspace.height / Math.max(1.0, totalH))
                    onPositionChanged: {
                        if (pressed) {
                            canvasItem.panY = workspace.height * 0.5 - position * totalH
                        }
                    }
                    Binding {
                        target: vScrollBar
                        property: "position"
                        value: Math.max(0.0, Math.min(1.0 - vScrollBar.size, (workspace.height * 0.5 - canvasItem.panY) / Math.max(1.0, vScrollBar.totalH)))
                        when: !vScrollBar.pressed
                        restoreMode: Binding.RestoreBindingOrValue
                    }
                    background: Rectangle {
                        color: theme.scrollTrack
                    }
                    contentItem: Rectangle {
                        implicitWidth: 12
                        radius: 4
                        color: vScrollBar.pressed ? theme.scrollThumbPressed : (vScrollBar.hovered ? theme.scrollThumbHover : theme.scrollThumb)
                    }
                }

                ScrollBar {
                    id: hScrollBar
                    objectName: "workspaceHScrollBar"
                    z: 10
                    hoverEnabled: true
                    active: true
                    orientation: Qt.Horizontal
                    height: 12
                    policy: ScrollBar.AsNeeded
                    anchors.left: parent.left
                    anchors.right: parent.right
                    anchors.rightMargin: vScrollBar.visible ? 12 : 0
                    anchors.bottom: parent.bottom
                    readonly property real scaledW: canvasItem.canvasWidth * canvasItem.zoom
                    readonly property real totalW: scaledW + workspace.width
                    visible: canvasItem.showCanvas && (pressed || scaledW > workspace.width || Math.abs(canvasItem.panX - (workspace.width - scaledW) * 0.5) > 2)
                    size: Math.min(1.0, workspace.width / Math.max(1.0, totalW))
                    onPositionChanged: {
                        if (pressed) {
                            canvasItem.panX = workspace.width * 0.5 - position * totalW
                        }
                    }
                    Binding {
                        target: hScrollBar
                        property: "position"
                        value: Math.max(0.0, Math.min(1.0 - hScrollBar.size, (workspace.width * 0.5 - canvasItem.panX) / Math.max(1.0, hScrollBar.totalW)))
                        when: !hScrollBar.pressed
                        restoreMode: Binding.RestoreBindingOrValue
                    }
                    background: Rectangle {
                        color: theme.scrollTrack
                    }
                    contentItem: Rectangle {
                        implicitHeight: 12
                        radius: 4
                        color: hScrollBar.pressed ? theme.scrollThumbPressed : (hScrollBar.hovered ? theme.scrollThumbHover : theme.scrollThumb)
                    }
                }
            }

                Rectangle {
                    id: statusBar
                    objectName: "statusBar"
                    Layout.fillWidth: true
                    Layout.preferredHeight: 24
                    color: theme.statusBarBg

                    Rectangle {
                        anchors.left: parent.left
                        anchors.right: parent.right
                        anchors.top: parent.top
                        height: 1
                        color: theme.divider
                    }

                    RowLayout {
                        anchors.fill: parent
                        anchors.leftMargin: 12
                        anchors.rightMargin: 12
                        spacing: 18

                        Text {
                            id: lblStatusCoords
                            objectName: "lblStatusCoords"
                            text: canvasItem.hasHoverPixel ? (canvasItem.hoverX + ", " + canvasItem.hoverY + " px") : "--, -- px"
                            font.pixelSize: 11
                            color: theme.textPrimary
                            Layout.minimumWidth: 96
                        }

                        Text {
                            id: lblStatusDimensions
                            objectName: "lblStatusDimensions"
                            text: canvasItem.canvasWidth + " × " + canvasItem.canvasHeight + " px"
                            font.pixelSize: 11
                            color: theme.textPrimary
                        }

                        Item { Layout.fillWidth: true }

                        Text {
                            id: lblStatusLayer
                            objectName: "lblStatusLayer"
                            text: i18n.t("status.layerPrefix") + i18n.displayLayerName(canvasItem.activeLayerName)
                            font.pixelSize: 11
                            color: theme.textPrimary
                            elide: Text.ElideRight
                        }
                    }
                }
            }

            Rectangle {
                id: sidePanel
                objectName: "sidePanel"
                visible: !window.sidePanelCollapsed
                Layout.preferredWidth: 329
                Layout.minimumWidth: 329
                Layout.maximumWidth: 329
                Layout.fillHeight: true
                color: theme.panelBg
                border.color: theme.divider
                border.width: 1

                BrushesPanel {}
                ShapesPanel {}
                StickersPanel {}
                TextPanel {}
                EffectsPanel {}
                CanvasPanel {}
                LayersPanel {}
                SelectionPanel {}
            }
        }
    }

    DropArea {
        id: windowDropArea
        objectName: "windowDropArea"
        anchors.fill: parent
        enabled: !window.hasOpenModal
        z: 50
        onEntered: function(drag) {
            if (!window.hasOpenModal && drag.hasUrls && drag.urls.length > 0 && window.isSupportedDropFile(drag.urls[0].toString())) {
                drag.accept(Qt.CopyAction)
            } else {
                drag.accepted = false
            }
        }
        onDropped: function(drop) {
            if (!window.hasOpenModal && drop.hasUrls && drop.urls.length > 0) {
                if (window.handleDroppedFile(drop.urls[0].toString())) {
                    drop.accept(Qt.CopyAction)
                }
            }
        }
    }

    // Painel de menu lateral esquerdo modular
    MainMenuOverlay {}

    // Modais modulares do documento
    ConfirmUnsavedModal {
        id: dialogConfirmUnsaved
    }

    ConfirmFlattenModal {
        id: dialogConfirmFlatten
    }

    ExportDialogModal {
        id: exportDialog
    }

    SettingsModal {
        id: settingsDialog
    }

    RecoveryModal {
        id: recoveryDialog
    }

    LanguageWelcomeModal {
        id: languageWelcomeDialog
    }

    ColorDialogModal {
        id: colorDialog
        objectName: "colorDialog"
        anchors.fill: parent
        z: 1000
        onColorAccepted: function(chosenColor, addToPalette) {
            if (window.colorDialogTarget === "shapeStroke") {
                canvasItem.shapeStrokeColor = chosenColor
            } else if (window.colorDialogTarget === "shapeFill") {
                canvasItem.shapeFillColor = chosenColor
                if (!canvasItem.shapeHasFill && !canvasItem.shapeIsOpen) {
                    canvasItem.shapeHasFill = true
                }
            } else if (window.colorDialogTarget === "textBg") {
                canvasItem.textBackgroundColor = chosenColor
            } else if (window.colorDialogTarget === "exportBg") {
                exportDialog.bgColor = chosenColor
                exportDialog.refreshPreview()
            } else {
                canvasItem.activeColor = chosenColor
            }
            if (addToPalette) {
                canvasItem.addColorToPalette(chosenColor)
            }
            window.colorDialogTarget = "active"
        }
        onCanceled: {
            window.colorDialogTarget = "active"
        }
    }

    Rectangle {
        id: bannerError
        objectName: "bannerError"
        visible: canvasItem.lastError !== ""
        anchors.horizontalCenter: parent.horizontalCenter
        anchors.top: parent.top
        anchors.topMargin: (window.menuOpen || window.hasOpenModal) ? 16 : (topBar.height + contextSubBar.height + (canvasItem.activeLayerHidden ? 52 : 12))
        color: "#C62828"
        radius: 4
        height: 36
        width: Math.min(parent.width - 32, errorBannerRow.implicitWidth + 24)
        z: 1100

        Timer {
            id: errorDismissTimer
            interval: 6000
            repeat: false
            onTriggered: canvasItem.clearError()
        }

        Connections {
            target: canvasItem
            function onLastErrorChanged() {
                if (canvasItem.lastError !== "") {
                    errorDismissTimer.restart()
                } else {
                    errorDismissTimer.stop()
                }
            }
        }

        RowLayout {
            id: errorBannerRow
            anchors.fill: parent
            anchors.leftMargin: 12
            anchors.rightMargin: 8
            spacing: 10

            Text {
                id: labelErrorBanner
                objectName: "labelErrorBanner"
                text: canvasItem.lastError
                color: "#FFFFFF"
                font.bold: true
                font.pixelSize: 13
                elide: Text.ElideRight
                Layout.maximumWidth: Math.max(120, window.width - 140)
            }

            FluentButton {
                id: btnDismissError
                objectName: "btnDismissError"
                text: i18n.t("common.close")
                implicitHeight: 24
                leftPadding: 10
                rightPadding: 10
                font.pixelSize: 11
                onClicked: canvasItem.clearError()
            }
        }
    }
}
