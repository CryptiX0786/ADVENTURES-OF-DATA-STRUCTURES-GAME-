#include <wx/wx.h>

class MyApp : public wxApp
{
public:
    virtual bool OnInit();
};

class MyFrame : public wxFrame
{
public:
    MyFrame(const wxString &title, const wxPoint &pos, const wxSize &size);
};

#include "GameEngine.h"

wxIMPLEMENT_APP(MyApp);

bool MyApp::OnInit()
{
    MyFrame *frame = new MyFrame("Time-Loop Tower", wxPoint(50, 50), wxSize(480+16, 320+39)); // 15*32=480, 10*32=320, plus borders
    frame->Show(true);
    frame->Maximize(true);
    return true;
}

MyFrame::MyFrame(const wxString &title, const wxPoint &pos, const wxSize &size)
    : wxFrame(NULL, wxID_ANY, title, pos, size, wxDEFAULT_FRAME_STYLE | wxMAXIMIZE)
{
    // Create the Game Engine as a child of the frame
    new GameEngine(this);
}
