#ifndef GAMEENGINE_H
#define GAMEENGINE_H

#include <wx/wx.h>
#include <vector>
#include "GameState.h"
#include "TimeStack.h"

class GameEngine : public wxWindow
{
public:
    GameEngine(wxWindow *parent);
    ~GameEngine();

    void InitGame();

protected:
    void OnPaint(wxPaintEvent &event);
    void OnKeyDown(wxKeyEvent &event);
    void OnTimer(wxTimerEvent &event);
    void OnSize(wxSizeEvent &event);

private:
    void Render(wxDC &dc);
    void Update();

    // Stack Operations
    void PushState();
    void PopState(); // Rewind
    void CheckInteractions();
    void UndoState();

    // Queue Operations (FIFO)
    void HandleKeyCollection();
    void HandleKeyUsage();
    bool TryUseKey(Point slotPos);

    // Linked List Operations
    void HandleChainActivation();
    void ActivateChainSequence();
    void RenderChainConnections(wxDC &dc);

    // Helpers
    bool IsWalkable(int x, int y);
    void RecalculateLayout();

    wxTimer *m_timer;

    // Core Data
    GameState m_currentState;
    TimeStack m_timeStack;

    // Ghost Replay
    std::vector<GameState> m_ghostReplayQueue;
    int m_ghostFrameIndex;

    // Config
    // Config
    int m_tileSize;
    int m_offsetX; // Centering offset
    int m_offsetY;
    int m_gridWidth;
    int m_gridHeight;

    // Level Management
    std::vector<std::string> m_levels;
    int m_currentLevelIndex;

    void LoadNextLevel();

    // Theme Support
    struct Theme
    {
        wxColor bg, wall, floor, plate, activePlate, door, openDoor, text, ghost;
    };
    bool m_isDarkMode;
    Theme GetTheme();

    wxDECLARE_EVENT_TABLE();
};

#endif // GAMEENGINE_H
