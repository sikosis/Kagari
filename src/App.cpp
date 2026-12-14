//----------------------------------------------------------------------
// Kagari
//  Intelligent Laucher.
//

#include <AppKit.h>
#include <InterfaceKit.h>
#include <StorageKit.h>
#include <Deskbar.h>
#include <FindDirectory.h>
#include <Path.h>
#include "YApplication.h"
#include "YProperty.h"
#include "YDialog.h"
#include "KagariApp.h"
#include "KagariDefs.h"
#include "KagariInfo.h"
#include "KagariMenu.h"
#include "KagariView.h"
#include "KagariPane.h"
#include <iostream>


//----------------------------------------------------------------------
YProperty  *k_pref;
KagariApp  *k_app;
KagariInfo *k_info;

static y_property_arg
sPropertyArgs[] =
{
  {"display_flag", B_INT32_TYPE, "1"},
  {"expire_date", B_INT32_TYPE, "30"},

  {"menu_display_top", B_INT32_TYPE, "20"},
  {"menu_icon_size", B_INT32_TYPE, "16"},
  {"menu_avoid_deskbar", B_INT32_TYPE, "1"},

  {"pane_position", B_POINT_TYPE, "100 50"},
  {"pane_width", B_INT32_TYPE, "3"},
  {"pane_height", B_INT32_TYPE, "3"},
  {"pane_icon_size", B_INT32_TYPE, "32"},
  {"pane_lock", B_INT32_TYPE, "0"},
  {"pane_on_top", B_INT32_TYPE, "1"},

  {"pref_position", B_POINT_TYPE, "100 200"},
  
  {NULL},
};


    
//----------------------------------------------------------------------

KagariApp::KagariApp(void)
  : YApplication(cAppSignature)
  , mMenuLastClosed(0)
  , mPref(NULL)
  , mAbout(NULL)
{
  BPath settingsDirectory;
  BPath preferences;
  BPath launchLog;
  status_t status = find_directory(B_USER_SETTINGS_DIRECTORY, &settingsDirectory);
  if (status == B_OK)
    status = settingsDirectory.Append("Kamnagi/Kagari");
  if (status == B_OK)
    status = create_directory(settingsDirectory.Path(), 0755);
  if (status == B_OK)
    {
      preferences.SetTo(settingsDirectory.Path(), "preferences");
      launchLog.SetTo(settingsDirectory.Path(), "launch.log");
    }
  else
    cerr << "Kagari: could not open the settings directory (" << status << ")\n";

  k_pref = mProperty = new YProperty(preferences.Path(), sPropertyArgs);
  k_app = this;

  cout << "begin info initiarize.\n";

  k_info = mInfo = new KagariInfo(launchLog.Path());

  k_pref->StartWatching("display_flag", this);

  mInfo->Run();

  cout << "begin popup menu initiarize.\n";

  mMenu = new KagariAppMenu("", mInfo);

  cout << "begin floating launcher initiarize.\n";

  mPane = new KagariPane();
  //  mPane->Show();

  cout << "begin preference initiarize.\n";

  //  mPref = new KagariPreferences();
  //  mPref->Show();

  cout << "initiarize finished.\n";

  this->DisplayFlagModified();
}


KagariApp::~KagariApp(void)
{
}

static void
RemoveDeskbarReplicant(BDeskbar& deskbar)
{
  int32 id;
  if (deskbar.GetItemInfo(cViewName, &id) != B_OK || id < 0)
    return;

  // Removal is asynchronous. Query the ID again to check the result.
  if (deskbar.RemoveItem(id) != B_OK || deskbar.HasItem(id))
    cerr << "Kagari: could not remove the Deskbar replicant\n";
}

bool
KagariApp::QuitRequested()
{
  // The windows use the preferences and launch history in their destructors.
  if (!YApplication::QuitRequested())
    return false;

  mPane = nullptr;
  mPref = nullptr;
  mAbout = nullptr;

  if (mInfo->Lock())
    mInfo->Quit();

  mProperty->StopWatching("display_flag", this);
  delete mProperty;

  delete mMenu;

  return true;
}


void
KagariApp::Quit()
{
  BDeskbar deskbar;
  RemoveDeskbarReplicant(deskbar);
  YApplication::Quit();
}


void
KagariApp::DisplayFlagModified(void)
{
  int32 flag;

  flag = k_pref->GetInt32("display_flag");

  mPane->Lock();

  if (flag == K_DISPLAY_LAUNCHER_AND_DESKBAR ||
      flag == K_DISPLAY_LAUNCHER)
    {
      if (mPane->IsHidden())
	mPane->Show();
    }
  else
    {
      if (!mPane->IsHidden())
	mPane->Hide();
    }

  mPane->Unlock();

  BDeskbar deskbar;

  if (flag == K_DISPLAY_LAUNCHER_AND_DESKBAR ||
      flag == K_DISPLAY_DESKBAR)
    {
      if (!deskbar.HasItem(cViewName))
	{
	  KagariView *view =
	    new KagariView(BMessenger(this),
			   BRect(0, 0, 15, 15),
			   cViewName,
			   this->DuplicateMiniIcon());
	  deskbar.AddItem(view); 
	  delete view;
	}
    }
  else
    RemoveDeskbarReplicant(deskbar);
}
	


void
KagariApp::MessageReceived(BMessage *msg)
{
  switch (msg->what)
    {
    default:
      BApplication::MessageReceived(msg);
      break;
      
    case K_PREFERENCES_REQUESTED:
      {
	if (mPref)
	  {
	    mPref->Lock();
	    mPref->Activate();
	    mPref->Unlock();
	  }
	else
	  {
	    mPref = new KagariPreferences();
	    mPref->Show();
	  }
	break;
      }

    case K_PREFERENCES_QUITED:
      {
	if (!mPref)
	  break;

	mPref = NULL;
	break;
      }

    case K_ABOUT_REQUESTED:
      {
	if (mAbout)
	  {
	    mAbout->Lock();
	    mAbout->Activate();
	    mAbout->Unlock();
	  }
	else
	  {
	    mAbout = new KagariAbout();
	    mAbout->Show();
	  }
	break;
      }

    case K_ABOUT_QUITED:
      {
	if (!mAbout)
	  break;

	mAbout = NULL;
	break;
      }

    case B_MOUSE_DOWN:
      {
	bigtime_t when;

	msg->FindInt64("when", &when);
	if (when < mMenuLastClosed)
	  break;

	BPoint point = msg->FindPoint("where");

	BRect range = BRect(point.x - 5, point.y - 5,
			    point.x + 5, point.y + 5);

	mMenu->Go(point, true, false, range);

	mMenuLastClosed = system_time();

	break;
      }

    case Y_PROPERTY_MODIFIED:
      {
	if (strcmp(msg->FindString("name"), "display_flag") == 0)
	  this->DisplayFlagModified();
	break;
      }
    }
}


//----------------------------------------------------------------------
int
main(void)
{
  KagariApp app;
  app.Run();

  return 0;
}


