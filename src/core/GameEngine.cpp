#include "GameEngine.h"
#include <wx/dcbuffer.h>
#include "LevelLoader.h"
#include "LevelGenerator.h"
#include <wx/msgdlg.h>
#include <cmath>

wxBEGIN_EVENT_TABLE(GameEngine, wxWindow)
    EVT_PAINT(GameEngine::OnPaint)
        EVT_KEY_DOWN(GameEngine::OnKeyDown)
            EVT_TIMER(wxID_ANY, GameEngine::OnTimer)
                EVT_SIZE(GameEngine::OnSize)
                    wxEND_EVENT_TABLE()

                        GameEngine::GameEngine(wxWindow *parent)
    : wxWindow(parent, wxID_ANY), m_tileSize(32), m_gridWidth(15), m_gridHeight(10), m_ghostFrameIndex(0), m_offsetX(0), m_offsetY(0), m_isDarkMode(false)
{
    SetBackgroundStyle(wxBG_STYLE_PAINT);

    m_timer = new wxTimer(this);
    m_timer->Start(1000 / 60); // 60 FPS

    InitGame();
}

GameEngine::~GameEngine()
{
    m_timer->Stop();
    delete m_timer;
}

void GameEngine::InitGame()
{
    wxMessageBox(
        "Welcome to Data Structure Adventure!\n\n"
        "OBJECTIVE:\n"
        "Reach the Yellow Goal using THREE data structures!\n\n"
        "CONTROLS:\n"
        "- WASD / Arrows: Move\n"
        "- R: REWIND Time (Stack)\n"
        "- T: Toggle Light/Dark Mode\n\n"
        "DATA STRUCTURES:\n"
        "1. STACK (LIFO - Last In, First Out):\n"
        "   - Rewind creates a GHOST of your past self\n"
        "   - Ghost can hold Pressure Plates!\n\n"
        "2. QUEUE (FIFO - First In, First Out):\n"
        "   - Collect colored KEYS in order\n"
        "   - Use them in SAME order at locks\n\n"
        "3. LINKED LIST (Chain):\n"
        "   - Chain blocks activate in sequence\n"
        "   - Follow the chain from head to tail!\n\n"
        "Learn data structures while having fun!",
        "Instructions", wxOK | wxICON_INFORMATION);

    // Define Levels
    m_levels = {"level1.txt", "level2.txt", "level3.txt", "level4.txt"};
    m_currentLevelIndex = -1;

    LoadNextLevel();
}

void GameEngine::LoadNextLevel()
{
    m_currentLevelIndex++;

    // Check if we exhausted pre-defined levels
    if (m_currentLevelIndex >= m_levels.size())
    {
        // Infinite Mode!
        // wxMessageBox("Entering Infinite Mode!", "Procedural Generation", wxOK | wxICON_INFORMATION);

        // Generate Random Level
        m_gridWidth = 15;
        m_gridHeight = 11; // Must be odd for maze gen
        LevelGenerator::GenerateLevel(m_currentState, m_gridWidth, m_gridHeight);
    }
    else
    {
        std::string levelFile = m_levels[m_currentLevelIndex];

        // Smart Load: Check parent directory if not in CWD (handling build/ run)
        if (!wxFileExists(levelFile))
        {
            if (wxFileExists("../" + levelFile))
            {
                levelFile = "../" + levelFile;
            }
        }

        if (!LevelLoader::LoadLevel(levelFile, m_currentState, m_gridWidth, m_gridHeight))
        {
            wxMessageBox("Failed to load " + levelFile + "\nCWD: " + wxGetCwd(), "Error", wxICON_ERROR);
            Close();
            return;
        }
    }

    // Clear Stacks and Ghosts for new level
    while (!m_timeStack.IsEmpty())
        m_timeStack.Pop();
    m_ghostReplayQueue.clear();
    m_ghostFrameIndex = 0;

    // Ensure ghost is deactivated for new level
    m_currentState.ghostActive = false;
    m_currentState.ghostPos = {-1, -1};

    // Initial Push
    m_timeStack.Push(m_currentState);

    // Force layout recalculation for the new grid dimensions
    RecalculateLayout();

    Refresh();
}

void GameEngine::OnPaint(wxPaintEvent &event)
{
    wxAutoBufferedPaintDC dc(this);
    dc.Clear();
    Render(dc);
}

void GameEngine::Render(wxDC &dc)
{
    Theme theme = GetTheme();

    // Background
    dc.SetBackground(wxBrush(theme.bg));
    dc.Clear();

    // Draw Grid
    for (int y = 0; y < m_gridHeight; ++y)
    {
        for (int x = 0; x < m_gridWidth; ++x)
        {
            int tile = m_currentState.grid[y][x];
            wxRect rect(m_offsetX + x * m_tileSize, m_offsetY + y * m_tileSize, m_tileSize, m_tileSize);

            // Floor (Base)
            if (tile != TILE_WALL)
            {
                dc.SetBrush(wxBrush(theme.floor));
                dc.SetPen(*wxTRANSPARENT_PEN);
                dc.DrawRectangle(rect);
            }

            if (tile == TILE_WALL)
            {
                dc.SetBrush(wxBrush(theme.wall));
                dc.SetPen(wxPen(theme.bg, 1));
                dc.DrawRoundedRectangle(rect, 4);
            }
            else if (tile == TILE_PLATE)
            {
                dc.SetBrush(wxBrush(theme.plate));
                dc.DrawRoundedRectangle(rect.Deflate(4), 4);
            }
            else if (tile == TILE_PLATE_ACTIVE)
            {
                dc.SetBrush(wxBrush(theme.activePlate));
                dc.DrawRoundedRectangle(rect.Deflate(4), 4);
                dc.SetBrush(*wxTRANSPARENT_BRUSH);
                dc.SetPen(wxPen(*wxWHITE, 2));
                dc.DrawRoundedRectangle(rect.Deflate(4), 4);
            }
            else if (tile == TILE_DOOR_CLOSED)
            {
                dc.SetBrush(wxBrush(theme.door));
                dc.DrawRectangle(rect);
                dc.SetPen(wxPen(theme.text, 2));
                dc.DrawLine(rect.GetLeft(), rect.GetTop() + rect.GetHeight() / 2, rect.GetRight(), rect.GetTop() + rect.GetHeight() / 2);
            }
            else if (tile == TILE_DOOR_OPEN)
            {
                dc.SetBrush(wxBrush(theme.openDoor));
                dc.DrawRectangle(rect);
                dc.SetPen(wxPen(theme.text, 1, wxPENSTYLE_DOT));
                dc.DrawRectangle(rect.Deflate(2));
            }
            else if (tile == TILE_GOAL)
            {
                dc.SetBrush(wxBrush(wxColour(255, 215, 0))); // Gold
                dc.SetPen(wxPen(*wxWHITE, 2));
                dc.DrawCircle(rect.GetX() + m_tileSize / 2, rect.GetY() + m_tileSize / 2, m_tileSize / 3);
            }
            else if (tile == TILE_KEY)
            {
                // Draw key (diamond shape with color)
                wxPoint points[4];
                int cx = rect.GetX() + m_tileSize / 2;
                int cy = rect.GetY() + m_tileSize / 2;
                int size = m_tileSize / 3;
                points[0] = wxPoint(cx, cy - size);
                points[1] = wxPoint(cx + size, cy);
                points[2] = wxPoint(cx, cy + size);
                points[3] = wxPoint(cx - size, cy);

                wxColour keyColor(255, 100, 100); // Default Red
                // Find key color
                for (const auto &k : m_currentState.availableKeys)
                {
                    if (k.position.x == x && k.position.y == y)
                    {
                        switch (k.colorId)
                        {
                        case 0:
                            keyColor = wxColour(255, 50, 50);
                            break; // Red
                        case 1:
                            keyColor = wxColour(50, 100, 255);
                            break; // Blue
                        case 2:
                            keyColor = wxColour(50, 255, 50);
                            break; // Green
                        case 3:
                            keyColor = wxColour(255, 255, 50);
                            break; // Yellow
                        }
                        break;
                    }
                }

                dc.SetBrush(wxBrush(keyColor));
                dc.SetPen(wxPen(*wxWHITE, 2));
                dc.DrawPolygon(4, points);
            }
            else if (tile == TILE_KEY_SLOT)
            {
                // Draw key slot (square outline)
                wxColour slotColor(255, 100, 100); // Default Red
                // Find slot color
                for (size_t i = 0; i < m_currentState.keySlots.size(); ++i)
                {
                    if (m_currentState.keySlots[i].x == x && m_currentState.keySlots[i].y == y)
                    {
                        int cid = m_currentState.keySlotColors[i];
                        switch (cid)
                        {
                        case 0:
                            slotColor = wxColour(255, 50, 50);
                            break; // Red
                        case 1:
                            slotColor = wxColour(50, 100, 255);
                            break; // Blue
                        case 2:
                            slotColor = wxColour(50, 255, 50);
                            break; // Green
                        case 3:
                            slotColor = wxColour(255, 255, 50);
                            break; // Yellow
                        }
                        break;
                    }
                }

                dc.SetBrush(*wxTRANSPARENT_BRUSH);
                dc.SetPen(wxPen(slotColor, 3));
                dc.DrawRoundedRectangle(rect.Deflate(6), 4);

                dc.SetTextForeground(slotColor);
                wxString label = "L";
                // Show order number if needed? "L1", "L2"?
                // For now, just L is fine, but color matches key.
                wxSize textSize = dc.GetTextExtent(label);
                dc.DrawText(label, rect.GetX() + (rect.GetWidth() - textSize.GetWidth()) / 2, rect.GetY() + (rect.GetHeight() - textSize.GetHeight()) / 2);
            }
            else if (tile == TILE_CHAIN_BLOCK)
            {
                // Draw chain block (hexagon)
                dc.SetBrush(wxBrush(wxColour(255, 165, 0))); // Orange
                dc.SetPen(wxPen(wxColour(255, 215, 0), 2));  // Gold border
                dc.DrawRoundedRectangle(rect.Deflate(4), 6);
            }
        }
    }

    // NEW: Draw chain connections (linked list visualization)
    RenderChainConnections(dc);

    // Draw Ghost with glow effect
    if (m_currentState.ghostActive)
    {
        // Outer glow
        dc.SetBrush(wxBrush(wxColour(theme.ghost.Red(), theme.ghost.Green(), theme.ghost.Blue(), 50)));
        dc.SetPen(*wxTRANSPARENT_PEN);
        wxRect glowRect(m_offsetX + m_currentState.ghostPos.x * m_tileSize, m_offsetY + m_currentState.ghostPos.y * m_tileSize, m_tileSize, m_tileSize);
        dc.DrawRoundedRectangle(glowRect.Deflate(-2), 10);

        // Inner ghost
        dc.SetBrush(wxBrush(theme.ghost));
        wxRect rect(m_offsetX + m_currentState.ghostPos.x * m_tileSize, m_offsetY + m_currentState.ghostPos.y * m_tileSize, m_tileSize, m_tileSize);
        dc.DrawRoundedRectangle(rect.Deflate(2), 8);

        // Highlight
        wxRect highlightRect = rect.Deflate(6);
        highlightRect.Offset(0, -2);
        dc.SetBrush(wxBrush(wxColour(255, 255, 255, 80)));
        dc.DrawRoundedRectangle(highlightRect, 6);
    }

    // Draw Player with shadow and glow
    // Shadow
    wxRect shadowRect(m_offsetX + m_currentState.playerPos.x * m_tileSize, m_offsetY + m_currentState.playerPos.y * m_tileSize, m_tileSize, m_tileSize);
    shadowRect = shadowRect.Deflate(1);
    shadowRect.Offset(2, 2);
    dc.SetBrush(wxBrush(wxColour(0, 0, 0, 60)));
    dc.SetPen(*wxTRANSPARENT_PEN);
    dc.DrawRoundedRectangle(shadowRect, 8);

    // Outer glow
    dc.SetBrush(wxBrush(wxColour(0, 191, 255, 80)));
    wxRect glowRect(m_offsetX + m_currentState.playerPos.x * m_tileSize, m_offsetY + m_currentState.playerPos.y * m_tileSize, m_tileSize, m_tileSize);
    dc.DrawRoundedRectangle(glowRect.Deflate(-1), 10);

    // Player body
    dc.SetBrush(wxBrush(wxColour(0, 191, 255))); // Deep Sky Blue
    dc.SetPen(wxPen(*wxWHITE, 2));
    wxRect pRect(m_offsetX + m_currentState.playerPos.x * m_tileSize, m_offsetY + m_currentState.playerPos.y * m_tileSize, m_tileSize, m_tileSize);
    dc.DrawRoundedRectangle(pRect.Deflate(2), 8);

    // Highlight
    wxRect highlightRect = pRect.Deflate(6);
    highlightRect.Offset(0, -2);
    dc.SetBrush(wxBrush(wxColour(255, 255, 255, 120)));
    dc.SetPen(*wxTRANSPARENT_PEN);
    dc.DrawRoundedRectangle(highlightRect, 6);

    // Draw Stats
    dc.SetTextForeground(theme.text);
    dc.SetFont(wxFont(12, wxFONTFAMILY_DEFAULT, wxFONTSTYLE_NORMAL, wxFONTWEIGHT_BOLD));

    dc.DrawText(wxString::Format("Time Stack: %zu", m_timeStack.Size()), 20, 20);

    wxString levelText = (m_currentLevelIndex < m_levels.size()) ? wxString::Format("Level %d", m_currentLevelIndex + 1) : wxString("Infinite Mode");
    wxSize textSize = dc.GetTextExtent(levelText);
    dc.DrawText(levelText, GetClientSize().GetWidth() - textSize.GetWidth() - 20, 20);

    dc.SetFont(wxFont(10, wxFONTFAMILY_DEFAULT, wxFONTSTYLE_NORMAL, wxFONTWEIGHT_NORMAL));
    dc.DrawText("WASD: Move | R: Undo | T: Theme", 20, GetClientSize().GetHeight() - 30);

    // Stack Visualization
    int stackX = m_offsetX + m_tileSize * m_gridWidth + 20;
    int stackW = 16;
    int maxDisplay = m_gridHeight * m_tileSize;

    dc.SetBrush(wxBrush(theme.wall));
    dc.SetPen(*wxTRANSPARENT_PEN);
    dc.DrawRectangle(stackX, m_offsetY, stackW, maxDisplay);

    int count = m_timeStack.Size();
    int itemH = 3;

    dc.SetBrush(wxBrush(theme.text));
    for (int i = 0; i < count; ++i)
    {
        int y = m_offsetY + maxDisplay - (i + 1) * (itemH + 1);
        if (y < m_offsetY)
            break;
        dc.DrawRectangle(stackX + 2, y, stackW - 4, itemH);
    }
}

GameEngine::Theme GameEngine::GetTheme()
{
    Theme t;
    if (m_isDarkMode)
    {
        // Cyberpunk / Neon
        t.bg = wxColour(10, 10, 20);
        t.wall = wxColour(40, 40, 60);
        t.floor = wxColour(20, 20, 30);
        t.plate = wxColour(100, 100, 100);
        t.activePlate = wxColour(0, 255, 100); // Neon Green
        t.door = wxColour(255, 50, 50);        // Neon Red
        t.openDoor = wxColour(50, 20, 20);
        t.text = wxColour(0, 255, 255); // Cyan
        t.ghost = wxColour(0, 255, 255, 100);
    }
    else
    {
        // Modern Clean
        t.bg = wxColour(245, 245, 250);
        t.wall = wxColour(100, 110, 120);
        t.floor = wxColour(255, 255, 255);
        t.plate = wxColour(200, 200, 200);
        t.activePlate = wxColour(100, 200, 100); // Soft Green
        t.door = wxColour(160, 100, 80);         // Wood
        t.openDoor = wxColour(230, 210, 200);
        t.text = wxColour(50, 50, 60);
        t.ghost = wxColour(100, 150, 255, 100);
    }
    return t;
}

void GameEngine::RecalculateLayout()
{
    wxSize size = GetClientSize();
    if (m_gridWidth > 0 && m_gridHeight > 0)
    {
        // Calculate max allowed tile size with extra padding for UI elements
        int tileW = (size.GetWidth() - 100) / m_gridWidth;   // Extra padding for stack visualization
        int tileH = (size.GetHeight() - 100) / m_gridHeight; // Extra padding for text

        m_tileSize = std::min(tileW, tileH);
        if (m_tileSize < 16)
            m_tileSize = 16; // Minimum
        if (m_tileSize > 64)
            m_tileSize = 64; // Maximum for readability

        // Calculate Offsets to Center
        int contentW = m_tileSize * m_gridWidth;
        int contentH = m_tileSize * m_gridHeight;

        m_offsetX = (size.GetWidth() - contentW) / 2;
        m_offsetY = (size.GetHeight() - contentH) / 2;
    }
}

void GameEngine::OnSize(wxSizeEvent &event)
{
    RecalculateLayout();
    Refresh();
    event.Skip();
}

void GameEngine::Update()
{
    if (m_currentState.ghostActive)
    {
        if (m_ghostFrameIndex < m_ghostReplayQueue.size())
        {
            // Update Ghost Position from Replay Data
            // Note: In a real tick-based system we'd lerp, but for grid, we just snap
            // For now, let's just make the ghost exist.
            // In a turn-based game, Ghost moves when Player moves.
            // If real-time, it moves every N ticks.
            // Let's assume turn-based for Movement, but real-time for rendering?
            // The prompt implies a platformer/puzzle.
            // Let's stick to Turn-Based logic for inputs for now (easier stack management).
        }
        else
        {
            // Ghost finished replay? Wrap or disappear?
            // For now, loop or stay put.
        }
    }
}

void GameEngine::OnTimer(wxTimerEvent &event)
{
    Update();
    Refresh();
}

void GameEngine::OnKeyDown(wxKeyEvent &event)
{
    int dx = 0, dy = 0;
    bool moved = false;

    switch (event.GetKeyCode())
    {
    case 'W':
    case WXK_UP:
        dy = -1;
        break;
    case 'S':
    case WXK_DOWN:
        dy = 1;
        break;
    case 'A':
    case WXK_LEFT:
        dx = -1;
        break;
    case 'D':
    case WXK_RIGHT:
        dx = 1;
        break;
    case 'R': // Undo
        PopState();
        return;
    case 'T': // Theme Toggle
        m_isDarkMode = !m_isDarkMode;
        Refresh();
        return;
    }

    if (dx != 0 || dy != 0)
    {
        int newX = m_currentState.playerPos.x + dx;
        int newY = m_currentState.playerPos.y + dy;

        if (IsWalkable(newX, newY))
        {
            PushState(); // Save old state before moving
            m_currentState.playerPos.x = newX;
            m_currentState.playerPos.y = newY;
            moved = true;

            // Advance Ghost
            if (m_currentState.ghostActive)
            {
                if (m_ghostFrameIndex < m_ghostReplayQueue.size())
                {
                    m_currentState.ghostPos = m_ghostReplayQueue[m_ghostFrameIndex].playerPos;
                    m_ghostFrameIndex++;
                }
            }

            CheckInteractions();

            // NEW: Handle Queue mechanics (key collection/usage)
            HandleKeyCollection();
            HandleKeyUsage();

            // NEW: Handle Linked List mechanics (chain activation)
            HandleChainActivation();

            // Check Win Condition
            if (m_currentState.grid[newY][newX] == TILE_GOAL)
            {
                // Enforce Linked List Completion
                if (m_currentState.chainPuzzleActive && !m_currentState.chain.IsFullyActivated())
                {
                    wxMessageBox("You must activate the full chain (Linked List) before entering the goal!", "Chain Incomplete", wxOK | wxICON_WARNING);
                    // Push player back to previous position to prevent standing on goal
                    m_currentState = m_timeStack.Pop();
                    Refresh();
                    return;
                }

                wxMessageBox("Level Complete!", "Success", wxOK | wxICON_INFORMATION);
                LoadNextLevel();
            }
        }
    }
}

bool GameEngine::IsWalkable(int x, int y)
{
    if (x < 0 || x >= m_gridWidth || y < 0 || y >= m_gridHeight)
        return false;
    int tile = m_currentState.grid[y][x];
    return tile != TILE_WALL && tile != TILE_DOOR_CLOSED;
}

void GameEngine::CheckInteractions()
{
    // 1. Check if ANYONE (Player or Ghost) is on a Plate
    bool platePressed = false;
    Point pPos = m_currentState.playerPos;

    // Check Player
    if (m_currentState.grid[pPos.y][pPos.x] == TILE_PLATE || m_currentState.grid[pPos.y][pPos.x] == TILE_PLATE_ACTIVE)
        platePressed = true;

    // Check Ghost
    if (m_currentState.ghostActive)
    {
        Point gPos = m_currentState.ghostPos;
        if (gPos.x >= 0 && gPos.x < m_gridWidth && gPos.y >= 0 && gPos.y < m_gridHeight)
        {
            if (m_currentState.grid[gPos.y][gPos.x] == TILE_PLATE || m_currentState.grid[gPos.y][gPos.x] == TILE_PLATE_ACTIVE)
                platePressed = true;
        }
    }

    // 2. Open/Close Doors based on Plate
    // For simplicity, ALL plates toggle ALL doors in this level.
    // Preserving map "static" data is hard if we don't have a template.
    // But since 'grid' is copy-on-write via stack, we can just mutate it.
    // BUT we need to know where doors ARE.
    // Iterate grid.

    for (int y = 0; y < m_gridHeight; ++y)
    {
        for (int x = 0; x < m_gridWidth; ++x)
        {
            int &tile = m_currentState.grid[y][x];

            // Door Logic
            if (tile == TILE_DOOR_CLOSED && platePressed)
            {
                tile = TILE_DOOR_OPEN;
            }
            else if (tile == TILE_DOOR_OPEN && !platePressed)
            {
                // Warning: If player is IN the door when it closes?
                // Game Over or Stuck?
                // Let's prevent closing if occupied?
                if ((pPos.x == x && pPos.y == y) || (m_currentState.ghostActive && m_currentState.ghostPos.x == x && m_currentState.ghostPos.y == y))
                {
                    // Keep open
                }
                else
                {
                    tile = TILE_DOOR_CLOSED;
                }
            }

            // Plate Visual Logic
            if (tile == TILE_PLATE && platePressed)
                tile = TILE_PLATE_ACTIVE;
            else if (tile == TILE_PLATE_ACTIVE && !platePressed)
                tile = TILE_PLATE;
        }
    }
}

void GameEngine::PushState()
{
    m_timeStack.Push(m_currentState);
}

void GameEngine::PopState()
{
    if (m_timeStack.IsEmpty())
        return;

    // Single-Step Undo with Ghost Replay
    // The current state becomes part of the ghost's replay queue
    m_ghostReplayQueue.insert(m_ghostReplayQueue.begin(), m_currentState);

    // Pop the previous state
    m_currentState = m_timeStack.Pop();

    // Activate the Ghost to replay the recorded moves
    m_currentState.ghostActive = true;
    m_ghostFrameIndex = 0; // Reset to start of replay

    Refresh();
}

void GameEngine::UndoState()
{
    if (m_timeStack.IsEmpty())
        return;

    // Simple Undo: Just go back one step
    m_currentState = m_timeStack.Pop();

    // If we undo, we should probably clear the ghost if we were recording?
    // Or just let it be. For 'Undo', we don't assume a new timeline start.
    // It's just a correction.

    Refresh();
}

// ============================================================================
// QUEUE MECHANICS (FIFO - First In, First Out)
// ============================================================================

void GameEngine::HandleKeyCollection()
{
    Point pPos = m_currentState.playerPos;

    // Check if player is on a key
    for (size_t i = 0; i < m_currentState.availableKeys.size(); ++i)
    {
        KeyData &key = m_currentState.availableKeys[i];
        if (!key.collected && key.position == pPos)
        {
            // QUEUE OPERATION: Enqueue key color (FIFO)
            m_currentState.collectedKeys.Enqueue(key.colorId);
            key.collected = true;

            // Remove key from grid
            m_currentState.grid[pPos.y][pPos.x] = TILE_EMPTY;

            wxMessageBox(
                wxString::Format("Key collected! Queue size: %zu\nRemember: First In, First Out!",
                                 m_currentState.collectedKeys.Size()),
                "Queue (FIFO)", wxOK | wxICON_INFORMATION);
            break;
        }
    }
}

void GameEngine::HandleKeyUsage()
{
    Point pPos = m_currentState.playerPos;

    // Check if player is on a key slot
    for (size_t i = 0; i < m_currentState.keySlots.size(); ++i)
    {
        if (m_currentState.keySlots[i] == pPos)
        {
            TryUseKey(pPos);
            break;
        }
    }
}

bool GameEngine::TryUseKey(Point slotPos)
{
    // Find which slot this is
    int slotIndex = -1;
    for (size_t i = 0; i < m_currentState.keySlots.size(); ++i)
    {
        if (m_currentState.keySlots[i] == slotPos)
        {
            slotIndex = i;
            break;
        }
    }

    if (slotIndex == -1)
        return false;

    // FIFO ENFORCEMENT: Must use keys in order collected
    if (slotIndex != m_currentState.currentKeySlotIndex)
    {
        wxMessageBox(
            wxString::Format("Wrong slot! You must use keys in ORDER.\nNext slot to unlock: %d",
                             m_currentState.currentKeySlotIndex + 1),
            "Queue Order Error", wxOK | wxICON_WARNING);
        return false;
    }

    // Check if we have any keys
    if (m_currentState.collectedKeys.IsEmpty())
    {
        wxMessageBox("No keys in queue! Collect keys first.", "Queue Empty", wxOK | wxICON_WARNING);
        return false;
    }

    // QUEUE OPERATION: Dequeue (First Out)
    int keyColor = m_currentState.collectedKeys.Front();
    int requiredColor = m_currentState.keySlotColors[slotIndex];

    if (keyColor != requiredColor)
    {
        wxMessageBox(
            "Wrong key color! The FIRST key in your queue doesn't match this lock.\n"
            "Remember: FIFO - you must use keys in the order you collected them!",
            "Queue Order Violation", wxOK | wxICON_ERROR);
        return false;
    }

    // Correct key! Dequeue it
    m_currentState.collectedKeys.Dequeue();
    m_currentState.currentKeySlotIndex++;

    // Open the slot (change to empty or door open)
    m_currentState.grid[slotPos.y][slotPos.x] = TILE_EMPTY;

    wxMessageBox(
        wxString::Format("Key used! Queue size: %zu\nFIFO in action!",
                         m_currentState.collectedKeys.Size()),
        "Queue Success", wxOK | wxICON_INFORMATION);

    return true;
}

// ============================================================================
// LINKED LIST MECHANICS (Chain)
// ============================================================================

void GameEngine::HandleChainActivation()
{
    if (!m_currentState.chainPuzzleActive)
        return;

    Point pPos = m_currentState.playerPos;

    // Check if player stepped on chain head
    ChainBlock *head = m_currentState.chain.GetHead();
    if (head)
    {
        if (pPos == head->position && !head->activated)
        {
            ActivateChainSequence();
        }
    }
}

void GameEngine::ActivateChainSequence()
{
    // LINKED LIST OPERATION: Traverse from head to tail
    wxMessageBox(
        "Chain activated! Watch the sequence from HEAD to TAIL.\n"
        "This demonstrates Linked List traversal!",
        "Linked List Activation", wxOK | wxICON_INFORMATION);

    // Activate all blocks in sequence
    m_currentState.chain.ActivateChain();

    // Change tile to show activation
    ChainBlock *current = m_currentState.chain.GetHead();
    while (current)
    {
        Point pos = current->position;
        if (m_currentState.grid[pos.y][pos.x] == TILE_CHAIN_BLOCK)
        {
            m_currentState.grid[pos.y][pos.x] = TILE_PLATE_ACTIVE; // Reuse active plate visual
        }
        current = current->next;
    }

    Refresh();
}

void GameEngine::RenderChainConnections(wxDC &dc)
{
    if (!m_currentState.chainPuzzleActive)
        return;

    // Draw connections between chain blocks
    dc.SetPen(wxPen(wxColour(255, 215, 0), 3)); // Gold chain

    ChainBlock *current = m_currentState.chain.GetHead();
    while (current && current->next)
    {
        Point p1 = current->position;
        Point p2 = current->next->position;

        int x1 = m_offsetX + p1.x * m_tileSize + m_tileSize / 2;
        int y1 = m_offsetY + p1.y * m_tileSize + m_tileSize / 2;
        int x2 = m_offsetX + p2.x * m_tileSize + m_tileSize / 2;
        int y2 = m_offsetY + p2.y * m_tileSize + m_tileSize / 2;

        dc.DrawLine(x1, y1, x2, y2);

        // Draw arrow head
        double angle = atan2(y2 - y1, x2 - x1);
        int arrowSize = 8;
        int ax1 = x2 - arrowSize * cos(angle - 0.5);
        int ay1 = y2 - arrowSize * sin(angle - 0.5);
        int ax2 = x2 - arrowSize * cos(angle + 0.5);
        int ay2 = y2 - arrowSize * sin(angle + 0.5);

        dc.DrawLine(x2, y2, ax1, ay1);
        dc.DrawLine(x2, y2, ax2, ay2);

        current = current->next;
    }
}
