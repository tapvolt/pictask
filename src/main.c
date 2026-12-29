#include <proto/exec.h>
#include <proto/intuition.h>
#include <workbench/startup.h>

int main(void)
{
    struct Screen *screen = LockPubScreen("Workbench");
    if (!screen)
        return 20;

    struct Window *window = OpenWindowTags(NULL,
        WA_PubScreen, screen,
        WA_Title, "Pictask",
        WA_Width, 320,
        WA_Height, 140,
        WA_Flags, WFLG_DRAGBAR | WFLG_DEPTHGADGET | WFLG_CLOSEGADGET |
                  WFLG_ACTIVATE | WFLG_SMART_REFRESH,
        WA_IDCMP, IDCMP_CLOSEWINDOW,
        TAG_DONE);
    UnlockPubScreen(NULL, screen);
    if (!window)
        return 20;

    WaitPort(window->UserPort);
    struct Message *message;
    while ((message = GetMsg(window->UserPort)))
        ReplyMsg(message);

    CloseWindow(window);
    return 0;
}
