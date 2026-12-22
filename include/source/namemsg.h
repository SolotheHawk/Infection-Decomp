// namemsg.h -- the desktop screens' messages: every unit that includes this header
// gets its own copy of them (file-static), as retail's symbols show
//
// Invented file name: the debug info records these statics in 19 units
// (mother, sndSYS, evmng, demo, DataControl, opening, MediaTbl, desktop,
// desktopMode, acces, audio, mailer, webnews, savedata, htmltbl, walltbl,
// wavetbl, NameEntry, NameCodeTbl) but not the header that defines them.
//
// Each message is a run of NUL-terminated lines ended by an empty one; the
// one-line messages carry an empty second line as well. STR_ERR_NAME holds
// two two-line messages.

#ifndef NAMEMSG_H
#define NAMEMSG_H

// the name-entry dialogs
static char *STR_NAME = "Please enter your last name.\0\0";
static char *STR_SUR_NAME = "Please enter your user name.\0\0";
static char *STR_GAME_NAME = "Please enter your character's\0name.\0";
static char *STR_NAME_RESET = "Resetting last name.\0\0";
static char *STR_SURNAME_RESET = "Change to default settings.\0\0";
static char *STR_GAMENAME_RESET = "Change to default settings.\0\0";
static char *STR_ERR_NAME =
    "Please enter name.\0Cannot return further.\0"
    "That character name is already\0in use. Choose another.\0";
static char *STR_INFO_MSG_0 =
    "Registration process for\0\"The World\" is finished.\0";
static char *STR_INFO_MSG_1 =
    "Reconfirming your name and\0character name.\0";
static char *STR_INFO_MSG_2 = "User registration is approved.\0\0";
static char *STR_INFO_MSG_3 =
    "To start the game, select\0\"The World\" from your desktop.\0";
static char *STR_INFO_MSG_4 = "Please enjoy \"The World.\"\0\0";
static char *STR_INFO_MSG_5 = "Registering your first name.\0\0";
static char *STR_INFO_MSG_6 =
    "Registering character name.\0for use in the game.\0";

static char *InfoMsg[7] =
{
    STR_INFO_MSG_0,
    STR_INFO_MSG_1,
    STR_INFO_MSG_2,
    STR_INFO_MSG_3,
    STR_INFO_MSG_4,
    STR_INFO_MSG_5,
    STR_INFO_MSG_6,
};

static char *ResetMsg[3] =
{
    STR_NAME_RESET,
    STR_SURNAME_RESET,
    STR_GAMENAME_RESET,
};

static char *StrMsg[4] =
{
    STR_NAME,
    STR_SUR_NAME,
    STR_GAME_NAME,
    STR_ERR_NAME,
};

// a dialog's yes and no
static char *STR_YES = "YES";
static char *STR_NO = "NO";

// the memory card screens
static char *STR_LV = "Lv. ";
static char *STR_ALLTIME = "Time";
static char *STR_NODETA = "Unused";
static char *STR_DATA = "Data";
static char *STR_CLEAR = " Data Flag";
static char *STR_PARODY = " Parody Mode";

// the slot choice
static char *STR_MEMORYCARD = "MEMORY CARD";
static char *STR_SLOT1 = "slot 1";
static char *STR_SLOT2 = "slot 2";
static char *STR_NOFLG_DETA = "No Data Flag";

// the sound and movie player
static char *STR_STR_MODE = "Movie Mode";
static char *STR_SND_MODE = "Sound Mode";
static char *STR_STR_LOCK =
    "#YClear the game#W\0for #YVol.\0#W movies.\0Watch movies \0you've obtained.\0Change desktop \0"
    "music.\0???\0#YClear the game#W.\0Cannot be used in\0Parody Mode.\0";

// the mailer
static char *STR_NORES = "Don't reply";
static char *STR_SEND_COMP = "Reply sent.";
static char *STR_SEL_REMAIL = "Choose reply e-mail.";
static char *STR_SEND_MAIL = "Send e-mail?\0\0";
static char *STR_NEWMAIL = "You have new mail.\0\0";
static char *STR_MAIL = "You have \0 new mail.\0No new mail.\0 new mails.\0";

// the name-entry screen
static char *STR_YES_J = "YES\0\0";
static char *STR_NO_J = "NO\0\0";
// Shift-JIS: "please enter the reading"
static char *STR_WARNING = "\211\271\223\307\202\335\223\374\227\315\202\265\202\304\202\255\202\276\202\263\202\242\0\0";
static char *STR_ENTER2 = "";
static char *STR_ALLNAME_RESET = "Start from previous field.\0\0";
static char *STR_AFFIRMATION2 = "Registering name.\0Proceed?\0";
static char *STR_ENTRY_NAME = "Your Name\0\0";
static char *STR_ENTRY_GAME_NAME = "Character Name\0\0";

// the three titles of the name preview, the current field's one highlighted
static char *NameInfoBlock[3] =
{
    "#G\0User Name\0Character Name\0",
    "\0#GUser Name\0Character Name\0",
    "\0User Name\0#GCharacter Name\0",
};

#endif // NAMEMSG_H
