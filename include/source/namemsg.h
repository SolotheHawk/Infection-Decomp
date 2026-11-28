// namemsg.h -- the name-entry messages: every unit that includes this header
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

#endif // NAMEMSG_H
