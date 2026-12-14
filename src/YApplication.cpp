// My Application base
//

#include <AppKit.h>
#include <StorageKit.h>
#include <cstdio>
#include "YApplication.h"

YApplication *y_app;

YApplication::YApplication(const char *signature)
  : BApplication(signature)
  , mLargeIcon(BRect(0, 0, 31, 31), B_RGBA32)
  , mMiniIcon(BRect(0, 0, 15, 15), B_RGBA32)
{
  BFile file;
  BAppFileInfo app_file_info;
  app_info app_info;
  version_info ver_info;
  static const char* varieties = "dabggf";

  y_app = (YApplication*)be_app;

  if (GetAppInfo(&app_info) != B_OK)
    return;

  mName = app_info.ref.name;
  file.SetTo(&app_info.ref, B_READ_ONLY);
  app_file_info.SetTo(&file);

  app_file_info.GetIcon(&mLargeIcon, B_LARGE_ICON);
  app_file_info.GetIcon(&mMiniIcon,  B_MINI_ICON);
  mDescription = mName;
  if (app_file_info.GetVersionInfo(&ver_info, B_APP_VERSION_KIND) == B_OK)
    {
      char variety = ver_info.variety < 6 ? varieties[ver_info.variety] : '?';
      mVersion.SetToFormat("%u.%u.%u.%c%u", (unsigned)ver_info.major,
        (unsigned)ver_info.middle, (unsigned)ver_info.minor, variety,
        (unsigned)ver_info.internal);
      mDescription << " " << mVersion << ".\n" << ver_info.long_info;
    }
}


const BBitmap* 
YApplication::GetIcon(icon_size size)
{
  if (size == B_MINI_ICON)
    return &mMiniIcon;
  else if (size == B_LARGE_ICON)
    return &mLargeIcon;
  else
    return NULL;
}


BBitmap* 
YApplication::DuplicateLargeIcon(void)
{
  BMessage message;

  mLargeIcon.Archive(&message);
  return new BBitmap(&message);
}


BBitmap* 
YApplication::DuplicateMiniIcon(void)
{
  BMessage message;

  mMiniIcon.Archive(&message);
  return new BBitmap(&message);
}


const char*
YApplication::GetName(void)
{
  return mName.String();
}


const char*
YApplication::GetVersion(void)
{
  return mVersion.String();
}


const char*
YApplication::GetDescription(void)
{
  return mDescription.String();
}


void
YApplication::SetHelp(BView *view, const char *label)
{
  mHelper.SetHelp(view, label);
}
