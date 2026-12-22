// mailer.cpp -- the mail window of the desktop: the mail list, reading a mail and replying to it

#include "source/mailer.h"
#include "source/camera.h"
#include "source/sdmng.h"
#include "source/mother.h"
#include "source/mailtbl.h"
#include "source/mailtblp.h"
#include "source/deskmsg.h"
#include "source/evmng.h"
#include "source/sndlib.h"
#include "system/sysview.h"
#include "system/sprite.h"
#include "system/font.h"
#include "system/thread.h"
#include "system/libcc3d.h"
#include "system/libccs2.h"
#include "string.h"
#include "stdio.h"

/*
================
MailList_control::MainMailer
================
*/
int MailList_control::MainMailer()
{
    int m;
    ccMailData *tempmail;
    int replyflg;

    switch ( MailMode )
    {
    case 0:
        if ( maillist.size() == 0 )
        {
            if ( ( ccSys->pad[0].push & saveData->assignPADcancel ) && dtMenu->CheckMenuType() == -1 )
            {
                MailMode = 4;
                return 0;
            }
            return 0;
        }
        ccSeOn( 5 );
        SetPhot();
        kanji = new ccKanji[Numremit * 2];
        MailMode = 1;
        for ( m = 0; m < Numremit * 2; m++ )
        {
            kanji[m].SetLayer( kanjiLayer );
            SetSpriteColor( &kanji[m], 7 );
        }
    case 1:
        tempmail = MailList();
        if ( tempmail )
        {
            mail = tempmail;
            replyflg = FlgCheck( mail );
        }
        break;
    case 2:
        PreviewMail( mail );
        break;
    case 3:
        ReplyMail( mail );
        break;
    case 4:
        Resetmail();
        return -1;
    }
    return 0;
}

/*
================
MailList_control::MailList_control
================
*/
MailList_control::MailList_control()
{
    int n;

    reflg = 0;
    mailnumber = 0;
    mail = 0;
    preMode = 5;
    MailMode = 1;
    mailNO = 0;
    pushflg = 0;
    pushcnt = 0;
    counter = 0;
    kanji = 0;
    Numremit = 14;
    Mailview = 0;
    kMail = 0;
    NowPhot = 0;
    OldPhot = 0;
    kMail = 0;
    sentence = 0;
    ResSentence = 0;
    ResSen = 0;
    shiftRemit = 9;
    UpRemit = 4;
    IconScale = 1.0f;
    IconSFlg = 1;
    NewMailNum = 0;
    reskanji = 0;
    RepeatCount = 30;
    tmp_ResSen = 0;
    tmp_ResSentence = 0;
    Resetmail();
    laysize.x = 167.0f;
    laysize.y = 70.0f;
    laysize.wid = 318.0f;
    laysize.hi = 250.0f;
    scrsize.x = 5.0f;
    scrsize.y = 0.0f;
    scrsize.wid = 4.0f;
    scrsize.hi = 224.0f;
    resLayer = new ccLayer( 128, 0 );
    reskLayer = new ccLayer( 129, 0 );
    ressize.x = 90.0f;
    ressize.y = 230.0f;
    ressize.wid = 224.0f;
    ressize.hi = 72.0f;
    reLaysize.x = 90.0f;
    reLaysize.y = 270.0f;
    reLaysize.wid = 224.0f;
    reLaysize.hi = 80.0f;
    resLayer->SetViewFrameDesktop( reLaysize.x, reLaysize.y, reLaysize.wid, reLaysize.hi );
    reskLayer->SetViewFrameDesktop( reLaysize.x, reLaysize.y, reLaysize.wid, reLaysize.hi );
    resmask = new ccMask( 300, 0 );
    resmask->SetLayer( resLayer );
    resmask->SetTex( "xddesk01", "TEX_xddcurs1", 1 );
    InfoKanji = new ccKanji[1];
    for ( n = 0; n < 1; n++ )
    {
        InfoKanji[n].SetLayer( resLayer );
        SetSpriteColor( &InfoKanji[n], 7 );
    }
    MailnumKanji = new ccKanji;
    PhotName[0] = "CMP_xddphot01";
    PhotName[1] = "CMP_xddphot02";
    PhotName[2] = "CMP_xddphot03";
    PhotName[3] = "CMP_xddphot04";
    PhotName[4] = "CMP_xddphot05";
    PhotName[5] = "CMP_xddphot06";
    PhotName[6] = "CMP_xddphot07";
    PhotName[7] = "CMP_xddphot08";
    PhotName[8] = "CMP_xddphot09";
    PhotName[9] = "CMP_xddphot10";
    PhotName[10] = "CMP_xddphot11";
    PhotName[11] = "CMP_xddphot12";
    PhotName[12] = "CMP_xddphot13";
    PhotName[13] = "CMP_xddphot14";
    PhotName[14] = "CMP_xddphot15";
    PhotName[15] = "CMP_xddphot16";
    PhotName[16] = "CMP_xddphot17";
    PhotName[17] = "CMP_xddphot18";
    PhotName[18] = "CMP_xddphot19";
    PhotName[19] = "CMP_xddphot20";
    PhotName[20] = "CMP_xddphot21";
    PhotName[21] = "CMP_xddphot22";
    PhotName[22] = "CMP_xddphot23";
    PhotName[23] = "CMP_xddphot24";
    PhotName[24] = "CMP_xddphot25";
    PhotName[25] = "CMP_xddphot26";
    PhotName[26] = "CMP_xddphot27";
}

/*
================
MailList_control::~MailList_control
================
*/
MailList_control::~MailList_control()
{
    if ( kanji )
    {
        delete [] kanji;
    }
    if ( Mailview )
    {
        delete Mailview;
    }
    if ( OldPhot )
    {
        delete OldPhot;
        OldPhot = 0;
    }
    if ( NowPhot )
    {
        delete NowPhot;
        NowPhot = 0;
    }
    if ( reskanji )
    {
        delete [] reskanji;
    }
    if ( sentence )
    {
        delete [] sentence;
    }
    if ( kMail )
    {
        delete [] kMail;
    }
    if ( ResSentence )
    {
        delete [] ResSentence;
    }
    if ( ResSen )
    {
        delete [] ResSen;
    }
    TempResDataDel();
    delete [] InfoKanji;
    delete MailnumKanji;
    delete resLayer;
    delete reskLayer;
    delete resmask;
}

/*
================
MailList_control::SetBack
================
*/
void MailList_control::SetBack( ccStream *ccsc, ccLayer *layer, ccMask *mask1 )
{
    mask = mask1;
    kanjiLayer = layer;
    kanjiLayer->SetViewFrameDesktop( laysize.x, laysize.y, laysize.wid, laysize.hi );
    MailnumKanji->SetLayer( kanjiLayer );
    SetSpriteColor( MailnumKanji, 7 );
    MailviewList = "ANM_xddphot0";
    Mailview = new ccAnm;
    Mailview->SetAnm( ccsc, MailviewList, 0 );
    Mailview->Animate();
    Tempstream = ccsc;
}

/*
================
MailList_control::DrawBack
================
*/
void MailList_control::DrawBack()
{
    ccObj *tmp;

    tmp = (ccObj *)Mailview->GetSubst( "OBJ_xddphoto" );
    if ( NowPhot )
    {
        NowPhot->SetTransparency( tmp->GetTransparency() );
        NowPhot->Draw();
    }
    if ( Mailview )
    {
        Mailview->Animate();
        Mailview->Draw();
    }
    mask->SendPacket();
    resmask->SendPacket();
}

/*
================
MailList_control::TimeAlphaCurDraw
================
*/
void MailList_control::TimeAlphaCurDraw( int x, int y, int Modeflg, ccMask *MaskData )
{
    ccMask *TempMask;
    int Sw;
    int TmpAlpha;
    int tp1;
    int tp0;

    if ( MaskData != 0 )
    {
        TempMask = MaskData;
    }
    else
    {
        TempMask = mask;
    }
    Sw = ccSys->GetFrameRate();
    if ( Sw == 2 )
    {
        TmpAlpha = ccSys->count & 0x7f;
        tp0 = 64;
        tp1 = 128;
    }
    else
    {
        TmpAlpha = ( ccSys->count * 5 ) % 160;
        tp0 = 80;
        tp1 = 160;
    }
    if ( TmpAlpha >= tp0 )
    {
        TmpAlpha = tp1 - TmpAlpha;
    }
    if ( Modeflg != 0 )
    {
        TempMask->color[0][1] = ( TempMask->color[0][1] & 0xff ) | ( (unsigned long)(int)( 48.0f + TmpAlpha ) << 32 ); // the alpha word
        TempMask->SetUV( 0, 0 );
        TempMask->SetSize( 13, 10 );
    }
    else
    {
        TempMask->color[0][1] = ( TempMask->color[0][1] & 0xff ) | ( (unsigned long)(int)( 48.0f + TmpAlpha ) << 32 ); // the alpha word
        TempMask->SetUV( 208, 0 );
        TempMask->SetSize( 14, 11 );
    }
    TempMask->dx = x;
    TempMask->dy = y;
    TempMask->MakePacket( 0, 1 );
    TempMask->SendPacket();
    TempMask->SetAlpha( 128 );
}

/*
================
MailList_control::CurRepeat
================
*/
unsigned char MailList_control::CurRepeat( unsigned int key )
{
    if ( ( ccSys->pad[0].push & key ) && dtMenu->CheckMenuType() == -1 )
    {
        pushflg = 1;
        return 1;
    }
    if ( ( ccSys->pad[0].unpush & key ) && dtMenu->CheckMenuType() == -1 )
    {
        RepeatCount = 30;
        pushflg = 0;
        return 0;
    }
    if ( ( ccSys->pad[0].repeat & key ) && dtMenu->CheckMenuType() == -1 )
    {
        pushcnt++;
        if ( pushcnt == RepeatCount )
        {
            RepeatCount = 9;
            pushcnt = 2;
            return 1;
        }
    }
    return 0;
}

/*
================
MailList_control::SetPhot
================
*/
void MailList_control::SetPhot()
{
    ccMailData *tempmail;
    float pos[4];

    tempmail = maillist.at( mailNO );
    if ( OldPhot )
    {
        delete OldPhot;
        OldPhot = 0;
    }
    if ( NowPhot == 0 )
    {
        ccObj *tmp;

        NowPhot = new ccClump( Tempstream, PhotName[tempmail->fromNO] );
        tmp = (ccObj *)Mailview->GetSubst( "OBJ_xddphoto" );
        sceVu0CopyVector( pos, tmp->matrix[3] );
        NowPhot->SetTransMatrix( pos );
    }
    else
    {
        ccObj *tmp;

        OldPhot = NowPhot;
        NowPhot = new ccClump( Tempstream, PhotName[tempmail->fromNO] );
        tmp = (ccObj *)Mailview->GetSubst( "OBJ_xddphoto" );
        sceVu0CopyVector( pos, tmp->matrix[3] );
        NowPhot->SetTransMatrix( pos );
    }
}

/*
================
MailList_control::SetResPhot
================
*/
void MailList_control::SetResPhot()
{
    ccMailData *tempmail;
    float pos[4];

    tempmail = maillist.at( mailNO );
    if ( OldPhot )
    {
        delete OldPhot;
        OldPhot = 0;
    }
    if ( NowPhot == 0 )
    {
        ccObj *tmp;

        NowPhot = new ccClump( Tempstream, PhotName[0] );
        tmp = (ccObj *)Mailview->GetSubst( "OBJ_xddphoto" );
        sceVu0CopyVector( pos, tmp->matrix[3] );
        NowPhot->SetTransMatrix( pos );
    }
    else
    {
        ccObj *tmp;

        OldPhot = NowPhot;
        NowPhot = new ccClump( Tempstream, PhotName[0] );
        tmp = (ccObj *)Mailview->GetSubst( "OBJ_xddphoto" );
        sceVu0CopyVector( pos, tmp->matrix[3] );
        NowPhot->SetTransMatrix( pos );
    }
}

/*
================
MailList_control::Resetmail
================
*/
void MailList_control::Resetmail()
{
    MailMode = 0;
    PreResMode = 16;
    ResMode = 8;
    ResubMode = 8;
    reflg = 0;
    mailNO = 0;
    pushflg = 0;
    pushcnt = 0;
    PreResPos = 0;
    lock = 0;
    ResNo = 0;
    checkNo = 0;
    RePos = 0;
    Redel = 0;
    PrePos = 0;
    Predel = 0;
    MinMax = 0;
    alpha = 0;
    if ( mailnumber )
    {
        delete [] kanji;
        kanji = 0;
    }
    delete Mailview;
    Mailview = 0;
    if ( OldPhot )
    {
        delete OldPhot;
        OldPhot = 0;
    }
    if ( NowPhot )
    {
        delete NowPhot;
        NowPhot = 0;
    }
}

/*
================
MailList_control::AddMailList
================
*/
int MailList_control::AddMailList()
{
    int NewFlg;
    int parodyFlag;
    int no;
    int Flg;
    int mn;

    NewFlg = 0;
    parodyFlag = saveData->parodyFlag;
    for ( no = 0; no < 326; no++ )
    {
        mn = saveData->mailOrderList[no];
        if ( mn < 0 )
        {
            break;
        }
        Flg = saveData->CheckMail( mn );
        if ( Flg )
        {
            switch ( Flg )
            {
            case 4:
            case 5:
            case 6:
                if ( parodyFlag )
                {
                    MailTblp[mn].reFlg = 0;
                    MailTblp[mn].mailFlg = 1;
                }
                else
                {
                    MailTbl[mn].reFlg = 0;
                    MailTbl[mn].mailFlg = 1;
                }
                break;
            case 2:
                NewMailNum++;
                break;
            case 1:
                NewFlg = 1;
                NewMailNum++;
                break;
            }
            if ( parodyFlag )
            {
                ccInsertMail( maillist, maillist.begin(), &MailTblp[mn] );
                mailnumber = maillist.size();
            }
            else
            {
                ccInsertMail( maillist, maillist.begin(), &MailTbl[mn] );
                mailnumber = maillist.size();
            }
        }
    }
    return NewFlg;
}

/*
================
MailList_control::MailList
================
*/
ccMailData *MailList_control::MailList()
{
    ccMailData *mail;

    MoveLine();
    if ( ChangePhotFlg )
    {
        SetPhot();
    }
    SetLength( MinMax );
    WriteTitle( MinMax );
    if ( reflg == 1 && ( ccSys->pad[0].push & saveData->assignPADok ) && dtMenu->CheckMenuType() == -1 )
    {
        ccSeOn( 4 );
        mail = maillist.at( mailNO );
        pushflg = 0;
        pushcnt = 0;
        return mail;
    }
    else if ( ( ccSys->pad[0].push & saveData->assignPADcancel ) && dtMenu->CheckMenuType() == -1 )
    {
        MailMode = 4;
        return 0;
    }
    return 0;
}

/*
================
MailList_control::SetMailData
================
*/
void MailList_control::SetMailData( ccMailData *mail )
{
    int n;
    char *token;

    sentence = new char *[mail->line];
    kMail = new ccKanji[mail->line + 2];
    token = mail->sentence;
    for ( n = 0; n < mail->line; n++ )
    {
        sentence[n] = token;
        token = strchr( token, '\0' );
        token++;
        kMail[n].SetLayer( kanjiLayer );
        SetSpriteColor( &kMail[n], 7 );
    }
    kMail[mail->line].SetLayer( kanjiLayer );
    SetSpriteColor( &kMail[mail->line], 7 );
    ClearSpriteCtrl( &kMail[mail->line], 0x10 );
    ( &kMail[mail->line] + 1 )->SetLayer( kanjiLayer );
    SetSpriteColor( &kMail[mail->line] + 1, 7 );
    ClearSpriteCtrl( &kMail[mail->line] + 1, 0x10 );
}

/*
================
MailList_control::SetMailData
================
*/
void MailList_control::SetMailData( ccReMailData *mail )
{
    int n;
    char *token;

    ResSentence = new char *[mail->line];
    ResSen = new ccKanji[mail->line + 2];
    token = mail->sentence;
    for ( n = 0; n < mail->line; n++ )
    {
        ResSentence[n] = token;
        token = strchr( token, '\0' );
        token++;
        ResSen[n].SetLayer( kanjiLayer );
        SetSpriteColor( &ResSen[n], 7 );
    }
    ResSen[mail->line].SetLayer( kanjiLayer );
    SetSpriteColor( &ResSen[mail->line], 7 );
    ClearSpriteCtrl( &ResSen[mail->line], 0x10 );
    ( &ResSen[mail->line] + 1 )->SetLayer( kanjiLayer );
    SetSpriteColor( &ResSen[mail->line] + 1, 7 );
    ClearSpriteCtrl( &ResSen[mail->line] + 1, 0x10 );
}

/*
================
MailList_control::TempResDataDel
================
*/
unsigned char MailList_control::TempResDataDel()
{
    unsigned char flg;

    flg = 0;
    if ( tmp_ResSen )
    {
        delete [] tmp_ResSen;
        tmp_ResSen = 0;
        flg = 1;
    }
    if ( tmp_ResSentence )
    {
        delete [] tmp_ResSentence;
        tmp_ResSentence = 0;
        flg = 1;
    }
    return flg;
}

/*
================
MailList_control::WriteMail
================
*/
void MailList_control::WriteMail( int pos, ccMailData *mail )
{
    int remitpos;
    int n;

    remitpos = 0;
    for ( n = pos; n < mail->line; n++ )
    {
        kMail[n].SetPos( 8.0f, 48 + remitpos * 17 );
        kMail[n].Disp( sentence[n], -1, 1.0f, 1.0f );
        remitpos++;
        if ( Numremit == remitpos )
        {
            break;
        }
    }
    kMail[mail->line].SetPos( 140.0f, 24.0f );
    kMail[mail->line].Disp( mail->title, -1, 1.0f, 1.0f );
    ( &kMail[mail->line] + 1 )->SetPos( 22.0f, 24.0f );
    ( &kMail[mail->line] + 1 )->Disp( mail->from, -1, 1.0f, 1.0f );
    if ( mail->mailFlg == 0 )
    {
        mask->SetUV( 0, 13 );
        mask->SetSize( 13, 10 );
        mask->SetPos( 0.0f, 27.0f );
        mask->MakePacket( 0, 1 );
    }
    else
    {
        mask->SetUV( 192, 13 );
        mask->SetSize( 13, 10 );
        mask->SetPos( 0.0f, 27.0f );
        mask->MakePacket( 0, 1 );
    }
}

/*
================
MailList_control::WriteTitle
================
*/
#ifdef NON_MATCHING // 0040a3f0 WriteTitle__16MailList_controlFi OPEN: 434 of 435 words, size/frame: retail keeps &maillist.data_ in a register across the loop; exact with vector begin()/end() through a reference to data_ (mslvector.h)
void MailList_control::WriteTitle( int breakRemit )
{
    int counter = 0;
    int n = 0;
    char colortitle[34] = "";
    char colorfrom[20] = "";
    ccMailData **theIterator;
    int csr;

    csr = 0;
    strcpy( colortitle, "#G" );
    strcpy( colorfrom, "#G" );
    if ( IconSFlg )
    {
        IconScale += 0.012f;
        if ( IconScale > 1.3f )
        {
            IconScale = 1.3f;
            IconSFlg = 0;
        }
    }
    else
    {
        IconScale -= 0.012f;
        if ( IconScale < 1.0f )
        {
            IconScale = 1.0f;
            IconSFlg = 1;
        }
    }
    if ( maillist.size() )
    {
        for ( theIterator = maillist.begin() + breakRemit; theIterator != maillist.end(); theIterator++ )
        {
            mail = *theIterator;
            if ( mailNO == counter + breakRemit )
            {
                strcat( colortitle, mail->title );
                kanji[n].SetPos( 139.0f, 48 + counter * 17 );
                kanji[n].Disp( colortitle, -1, 1.0f, 1.0f );
                strcat( colorfrom, mail->from );
                ( &kanji[n] + 1 )->SetPos( 20.0f, 48 + counter * 17 );
                ( &kanji[n] + 1 )->Disp( colorfrom, -1, 1.0f, 1.0f );
                csr = counter;
            }
            else
            {
                kanji[n].SetPos( 139.0f, 48 + counter * 17 );
                kanji[n].Disp( mail->title, -1, 1.0f, 1.0f );
                ( &kanji[n] + 1 )->SetPos( 20.0f, 48 + counter * 17 );
                ( &kanji[n] + 1 )->Disp( mail->from, -1, 1.0f, 1.0f );
            }
            if ( mail->mailFlg == 0 )
            {
                mask->SetUV( 0, 13 );
                mask->SetSize( 13, 10 );
                mask->SetCenter( -6.0f, -17.0f );
                mask->Scale( IconScale, IconScale );
                mask->SetPos( 8.0f, 48.0f + 9.0f * ( IconScale - 1.0f ) + ( counter + 1 ) * 17 );
                mask->MakePacket( 0, 1 );
                mask->SetCenter( 0.0f, 0.0f );
            }
            else
            {
                mask->SetUV( 192, 13 );
                mask->SetSize( 13, 10 );
                mask->SetPos( 0.0f, 48 + counter * 17 );
                mask->MakePacket( 0, 1 );
            }
            counter++;
            if ( counter == Numremit )
            {
                break;
            }
            n += 2;
        }
    }
    char NUM[10] = "";
    char STR[80] = "";

    if ( NewMailNum > 0 )
    {
        dec2sjis( NewMailNum, NUM, 3, 0 );
        if ( NewMailNum == 1 )
        {
            sprintf( STR, "%s%s%s", ccKanjiStrSeparate( STR_MAIL, 0 ), NUM, ccKanjiStrSeparate( STR_MAIL, 1 ) );
        }
        else
        {
            sprintf( STR, "%s%s%s", ccKanjiStrSeparate( STR_MAIL, 0 ), NUM, ccKanjiStrSeparate( STR_MAIL, 3 ) );
        }
        MailnumKanji->SetPos( 20.0f, 3.0f );
        MailnumKanji->Disp( STR, -1, 1.0f, 1.0f );
    }
    else
    {
        MailnumKanji->SetPos( 20.0f, 3.0f );
        MailnumKanji->Disp( ccKanjiStrSeparate( STR_MAIL, 2 ), -1, 1.0f, 1.0f );
    }
    TimeAlphaCurDraw( 0, csr * 17 + 53, 0, 0 );
}
#endif

/*
================
MailList_control::PreviewMail
================
*/
#ifdef NON_MATCHING // 0040aac0 PreviewMail__16MailList_controlFP10ccMailData OPEN: 2 of 123 words, register/schedule: retail computes mail->NO before loading saveData; a ccSaveData member holding the index (sdmng.h) matches
void MailList_control::PreviewMail( ccMailData *mail )
{
    int check = 0; // the debug info records it; nothing reads it
    ccMailData *damymail = 0; // the debug info records it; nothing reads it
    int breakRemit = 0; // the debug info records it; nothing reads it

    switch ( preMode )
    {
    case 5:
        SetMailData( mail );
        preMode = 6;
    case 6:
        MoveLine( PrePos, mail->line );
        SetLength( PrePos, PrePos, mail );
        WriteMail( PrePos, mail );
        if ( ( ccSys->pad[0].push & saveData->assignPADcancel ) && dtMenu->CheckMenuType() == -1 )
        {
            preMode = 7;
            ccSeOn( 7 );
        }
        break;
    case 7:
        if ( preMode == 7 )
        {
            if ( Redel < 3 )
            {
                SetLength( PrePos, 0, mail );
                Redel++;
            }
            else
            {
                SetLength( PrePos, 0, mail );
                Redel = 0;
                PrePos = 0;
                if ( saveData->mailList[mail->NO] != 5 && saveData->mailList[mail->NO] != 6 )
                {
                    saveData->mailList[mail->NO] = 4;
                }
                if ( mail->mailFlg == 0 )
                {
                    NewMailNum--;
                }
                mail->mailFlg = 1;
                delete [] sentence;
                delete [] kMail;
                sentence = 0;
                kMail = 0;
                preMode = 5;
                MailMode = 1;
            }
        }
        break;
    }
}
#endif

/*
================
MailList_control::ReplyMail
================
*/
void MailList_control::ReplyMail( ccMailData *mail )
{
    switch ( preMode )
    {
    case 5:
        preMode = 6;
        SetMailData( mail );
        alpha = 0;
        resLayer->SetViewFrameDesktop( reLaysize.x, reLaysize.y, reLaysize.wid, reLaysize.hi );
    case 6:
        SubReplyMail( mail );
        break;
    case 7:
        if ( preMode == 7 )
        {
            if ( Redel != 1 )
            {
                Redel = 1;
            }
            else
            {
                if ( lock != 1 )
                {
                    if ( ( ccSys->pad[0].push & saveData->assignPADok ) && dtMenu->CheckMenuType() == -1 )
                    {
                        SetPhot();
                        pushflg = 0;
                        pushcnt = 0;
                    }
                    else
                    {
                        if ( alpha == 0 )
                        {
                            ccSeOn( 15 );
                        }
                        alpha += 5;
                        if ( alpha >= 128 )
                        {
                            alpha = 128;
                        }
                        SetA( InfoKanji, alpha );
                        InfoWindowEnd();
                        break;
                    }
                }
                ReplyMailDel( mail );
            }
        }
        break;
    }
}

/*
================
MailList_control::ReplyMailDel
================
*/
void MailList_control::ReplyMailDel( ccMailData *mail )
{
    Redel = 0;
    RePos = 0;
    MailMode = 1;
    if ( lock != 1 )
    {
        if ( mail->mailFlg == 0 )
        {
            NewMailNum--;
        }
        mail->reFlg = 0;
        mail->mailFlg = 1;
    }
    ResubMode = 8;
    lock = 0;
    delete [] sentence;
    delete [] kMail;
    sentence = 0;
    kMail = 0;
    preMode = 5;
}

/*
================
MailList_control::SubReplyMail
================
*/
void MailList_control::SubReplyMail( ccMailData *Mail )
{
    int remitpos = 0; // the debug info records it; nothing reads it
    int breakRemit = 0; // the debug info records it; nothing reads it
    int point = 0; // the debug info records it; nothing reads it
    int n = 0; // the debug info records it; nothing reads it
    int Resflg;

    Resflg = -1;
    switch ( ResubMode )
    {
    case 8:
        MoveLine( RePos, Mail->line );
    case 9:
        damyflg = 1;
        if ( ResubMode == 9 )
        {
            Resflg = ResWindow_Control( Mail );
        }
        if ( Resflg == 1 || Resflg == 0 )
        {
            ResubMode = 13;
        }
        if ( Resflg == 2 )
        {
            ResubMode = 8;
        }
        if ( Resflg == 5 )
        {
            preMode = 7;
        }
        SetLength( RePos, RePos, Mail );
        WriteMail( RePos, Mail );
        if ( ResubMode == 8
            && ( ccSys->pad[0].push & ( saveData->assignPADok | saveData->assignPADcancel ) )
            && dtMenu->CheckMenuType() == -1 && Resflg != 2 )
        {
            ccSeOn( 4 );
            ResubMode = 9;
        }
        break;
    case 13:
        Resflg = ResWindow_Control( Mail );
        if ( damyflg == 1 )
        {
            SetLength( RePos, 0, Mail );
            damyflg = 0;
        }
        if ( Resflg == 2 )
        {
            ResubMode = 9;
        }
        else if ( ( ccSys->pad[0].push & saveData->assignPADok ) && dtMenu->CheckMenuType() == -1 )
        {
            ResubMode = 14;
        }
        break;
    case 14:
        Resflg = ResWindow_Control( Mail );
        if ( Resflg == 1 )
        {
            ResubMode = 13;
        }
        if ( Resflg == 3 )
        {
            preMode = 7;
        }
        break;
    }
}

/*
================
MailList_control::ResWindow_Control
================
*/
#ifdef NON_MATCHING // 0040b1a0 ResWindow_Control__16MailList_controlFP10ccMailData OPEN: 8 of 660 words, register/schedule: retail computes mail->NO before loading saveData; a ccSaveData member setting mailList[n] (sdmng.h) matches
int MailList_control::ResWindow_Control( ccMailData *mail )
{
    int n;
    int A_Point;
    int endflg;

    endflg = 0;
    switch ( ResMode )
    {
    case 8:
        reskanji = new ccKanji[4];
        for ( n = 0; n < 4; n++ )
        {
            reskanji[n].SetLayer( reskLayer );
            SetSpriteColor( &reskanji[n], 7 );
        }
        alpha = 0;
        ResMode = 10;
        ResW_RDEL_Flg = 0;
        ResW_DEL_Flg = 0;
    case 10:
        alpha += 8;
        if ( alpha >= 128 )
        {
            alpha = 128;
            if ( TempResDataDel() == 0 )
            {
                ResMode = 9;
            }
        }
        SetA( reskanji, alpha );
        ResWindow( &reLaysize, 0 );
        ReplyList( mail, ResNo );
        break;
    case 9:
        if ( CurRepeat( 0x1000 ) )
        {
            ResNo--;
            ccSeOn( 6 );
        }
        if ( CurRepeat( 0x4000 ) )
        {
            ResNo++;
            ccSeOn( 6 );
        }
        if ( ResNo > 2 )
        {
            ResNo = 0;
        }
        if ( ResNo < 0 )
        {
            ResNo = 2;
        }
        if ( lock > 0 && ( ccSys->pad[0].push & saveData->assignPADok ) && dtMenu->CheckMenuType() == -1 )
        {
            pushflg = 0;
            pushcnt = 0;
            ccSeOn( 4 );
            if ( ResNo == 0 || ResNo == 1 )
            {
                SetResPhot();
                ResMode = 13;
                return ResNo;
            }
            else if ( ResNo == 2 )
            {
                ResMode = 15;
                lock = 1;
                return 4;
            }
        }
        else if ( lock > 0 && ( ccSys->pad[0].push & saveData->assignPADcancel ) && dtMenu->CheckMenuType() == -1 )
        {
            ccSeOn( 7 );
            alpha = 0;
            ResMode = 10;
            lock = 1;
            return 2;
        }
        ResWindow( &reLaysize, 0 );
        ReplyList( mail, ResNo );
        break;
    case 13:
        if ( ResNo == 0 )
        {
            PreviewRes( &mail->oneRes, -1 );
        }
        if ( ResNo == 1 )
        {
            PreviewRes( &mail->twoRes, -1 );
        }
        if ( ( ccSys->pad[0].push & saveData->assignPADok ) && dtMenu->CheckMenuType() == -1 )
        {
            ccSeOn( 4 );
            ResMode = 11;
            alpha = 0;
        }
        else if ( ( ccSys->pad[0].push & saveData->assignPADcancel ) && dtMenu->CheckMenuType() == -1 )
        {
            ccSeOn( 7 );
            ResW_RDEL_Flg = 1;
            alpha = 0;
            ResMode = 10;
            lock = 1;
            SetPhot();
            if ( ResW_RDEL_Flg )
            {
                if ( ResNo == 0 )
                {
                    PreviewRes( &mail->oneRes, -1 );
                }
                if ( ResNo == 1 )
                {
                    PreviewRes( &mail->twoRes, -1 );
                }
                ResW_RDEL_Flg = 0;
            }
            return 2;
        }
        break;
    case 11:
        alpha += 8;
        if ( alpha >= 128 )
        {
            alpha = 128;
            ResMode = 14;
        }
        SetA( reskanji, alpha );
        ResWindow( 0, 0 );
        CheckList( checkNo );
        if ( ResNo == 0 )
        {
            PreviewRes( &mail->oneRes, -1 );
        }
        if ( ResNo == 1 )
        {
            PreviewRes( &mail->twoRes, -1 );
        }
        break;
    case 14:
        if ( CurRepeat( 0x1000 ) )
        {
            checkNo++;
            ccSeOn( 6 );
        }
        else if ( CurRepeat( 0x4000 ) )
        {
            checkNo--;
            ccSeOn( 6 );
        }
        if ( checkNo > 1 )
        {
            checkNo = 0;
        }
        if ( checkNo < 0 )
        {
            checkNo = 1;
        }
        if ( ( ccSys->pad[0].push & saveData->assignPADok ) && dtMenu->CheckMenuType() == -1 )
        {
            ccSeOn( 4 );
            if ( checkNo == 1 )
            {
                if ( ResNo == 0 )
                {
                    PreviewRes( &mail->oneRes, checkNo );
                    A_Point = mail->NO;
                    saveData->mailList[A_Point] = 5;
                }
                if ( ResNo == 1 )
                {
                    PreviewRes( &mail->twoRes, checkNo );
                    A_Point = mail->NO;
                    saveData->mailList[A_Point] = 6;
                }
                if ( ResNo == 0 )
                {
                    PreviewRes( &mail->oneRes, checkNo );
                }
                if ( ResNo == 1 )
                {
                    PreviewRes( &mail->twoRes, checkNo );
                }
                alpha = 0;
                ResMode = 15;
                ResW_DEL_Flg = 1;
            }
            if ( checkNo == 0 )
            {
                if ( ResNo == 0 )
                {
                    PreviewRes( &mail->oneRes, checkNo );
                }
                if ( ResNo == 1 )
                {
                    PreviewRes( &mail->twoRes, checkNo );
                }
                ResMode = 13;
                return 1;
            }
        }
        else if ( ( ccSys->pad[0].push & saveData->assignPADcancel ) && dtMenu->CheckMenuType() == -1 )
        {
            if ( ResNo == 0 )
            {
                PreviewRes( &mail->oneRes, -1 );
            }
            if ( ResNo == 1 )
            {
                PreviewRes( &mail->twoRes, -1 );
            }
            ccSeOn( 7 );
            ResMode = 13;
            return 1;
        }
        if ( ResMode != 15 )
        {
            if ( ResNo == 0 )
            {
                PreviewRes( &mail->oneRes, -1 );
            }
            if ( ResNo == 1 )
            {
                PreviewRes( &mail->twoRes, -1 );
            }
        }
        if ( ResMode != 15 )
        {
            ResWindow( 0, 0 );
            CheckList( checkNo );
        }
        break;
    case 15:
        if ( ResMode == 15 )
        {
            TempResDataDel();
            if ( lock == 1 )
            {
                endflg = 3;
            }
            ResMode = 8;
            ResNo = 0;
            checkNo = 0;
            if ( ResW_DEL_Flg )
            {
                endflg = 1;
            }
            delete [] reskanji;
            reskanji = 0;
            if ( endflg == 0 )
            {
                return 2;
            }
            if ( endflg == 1 )
            {
                return 3;
            }
            if ( endflg == 3 )
            {
                return 5;
            }
        }
        break;
    }
    if ( ( ccSys->pad[0].unpush & ( saveData->assignPADok | saveData->assignPADcancel ) ) && dtMenu->CheckMenuType() == -1 )
    {
        lock = 2;
    }
    return -1;
}
#endif

// invented name: draws a reply's text from the line PreResPos on, then its title and sender
inline void MailList_control::WriteReMail( ccReMailData *mail )
{
    int remitpos;
    int n;

    for ( remitpos = PreResPos, n = 0; remitpos < mail->line; remitpos++ )
    {
        ResSen[remitpos].SetPosInt( 20, 48 + n * 17 );
        ResSen[remitpos].Disp( ResSentence[remitpos], -1, 1.0f, 1.0f );
        n++;
        if ( Numremit == n )
        {
            break;
        }
    }
    ResSen[mail->line].SetPos( 139.0f, 22.0f );
    ResSen[mail->line].Disp( mail->title, -1, 1.0f, 1.0f );
    ( &ResSen[mail->line] + 1 )->SetPos( 20.0f, 22.0f );
    ( &ResSen[mail->line] + 1 )->Disp( mail->from, -1, 1.0f, 1.0f );
}

/*
================
MailList_control::PreviewRes
================
*/
void MailList_control::PreviewRes( ccReMailData *mail, int flg )
{
    int breakRemit;
    int remitpos = 0; // the debug info records it; nothing reads it

    breakRemit = 0;
    switch ( PreResMode )
    {
    case 16:
        if ( tmp_ResSen )
        {
            break;
        }
        SetMailData( mail );
        PreResMode = 17;
    case 17:
        MoveLine( PreResPos, mail->line );
        if ( Numremit < Numremit + PreResPos )
        {
            breakRemit = PreResPos;
        }
        SetLength( PreResPos, breakRemit, mail );
        if ( ResMode == 13 )
        {
            if ( ( ccSys->pad[0].push & saveData->assignPADok ) && dtMenu->CheckMenuType() == -1 )
            {
                PreResMode = 18;
            }
            else if ( ( ccSys->pad[0].push & saveData->assignPADcancel ) && dtMenu->CheckMenuType() == -1 )
            {
                PreResPos = 0;
                PreResMode = 19;
            }
        }
        if ( PreResMode != 19 )
        {
            WriteReMail( mail );
        }
        break;
    case 18:
        if ( ResMode == 14 )
        {
            if ( ( ccSys->pad[0].push & saveData->assignPADok ) && dtMenu->CheckMenuType() == -1 )
            {
                if ( flg == 1 )
                {
                    PreResMode = 19;
                }
                if ( flg == 0 )
                {
                    PreResMode = 17;
                }
            }
            else if ( ( ccSys->pad[0].push & saveData->assignPADcancel ) && dtMenu->CheckMenuType() == -1 )
            {
                PreResMode = 17;
            }
        }
        if ( flg == -1 || flg == 0 )
        {
            WriteReMail( mail );
            SetLength( PreResPos, 0, mail );
        }
        break;
    case 19:
        if ( PreResMode == 19 )
        {
            mail->mailFlg = 1;
            tmp_ResSen = ResSen;
            tmp_ResSentence = ResSentence;
            ResSentence = 0;
            ResSen = 0;
            PreResMode = 16;
        }
        break;
    }
}

/*
================
MailList_control::SetA
================
*/
void MailList_control::SetA( ccKanji *kanji, int alpha )
{
    resmask->SetAlpha( alpha );
    kanji->SetAlpha( alpha );
    if ( ResMode == 10 || ResMode == 11 )
    {
        reskanji[0].SetAlpha( alpha );
        reskanji[1].SetAlpha( alpha );
        reskanji[2].SetAlpha( alpha );
        reskanji[3].SetAlpha( alpha );
    }
}

// invented name: the place of a window's bottom row of 8-pixel tiles (the y is worked out before the x is
// stored, as an inline function's result is)
static inline float ccBottomRowY( float height, int top )
{
    return height - 8.0f + top;
}

/*
================
MailList_control::ResWindow
================
*/
#ifdef NON_MATCHING // 0040c250 ResWindow__16MailList_controlFP4RECTi MATCH-PENDING: R17, census: float locals wid and hi, which the debug info does not record
void MailList_control::ResWindow( RECT *SetSize, int Sety )
{
    int na = 0; // the debug info records it; nothing reads it
    float hi;
    float wid;
    int X;
    int Y;

    resmask->SetSize( 8, 8 );
    if ( SetSize == 0 )
    {
        hi = ressize.hi;
        wid = ressize.wid;
    }
    else
    {
        hi = SetSize->hi;
        wid = SetSize->wid;
    }
    for ( X = 0; X <= wid; X += 8 )
    {
        if ( X > 7 )
        {
            resmask->SetUV( 128, 31 );
        }
        else
        {
            resmask->SetUV( 0, 31 );
        }
        if ( !( X < wid - 8.0f ) )
        {
            resmask->SetUV( 256, 31 );
        }
        resmask->SetPos( X, Sety );
        resmask->MakePacket( 0, 1 );
    }
    for ( Y = 8; Y < hi - 8.0f; Y += 8 )
    {
        for ( X = 0; X <= wid; X += 8 )
        {
            if ( X == 0 )
            {
                resmask->SetUV( 0, 39 );
            }
            else
            {
                resmask->SetUV( 128, 39 );
            }
            if ( !( X < wid - 8.0f ) )
            {
                resmask->SetUV( 256, 39 );
            }
            resmask->SetPos( X, Y + Sety );
            resmask->MakePacket( 0, 1 );
        }
    }
    for ( X = 0; X <= wid; X += 8 )
    {
        if ( X > 7 )
        {
            resmask->SetUV( 128, 47 );
        }
        else
        {
            resmask->SetUV( 0, 47 );
        }
        if ( !( X < wid - 8.0f ) )
        {
            resmask->SetUV( 256, 47 );
        }
        resmask->SetPos( X, ccBottomRowY( hi, Sety ) );
        resmask->MakePacket( 0, 1 );
    }
}
#endif

/*
================
MailList_control::SetLength
================
*/
void MailList_control::SetLength( int breakRemit )
{
    float Len;
    float moveY;
    float y;
    float Temp;
    float x;
    float T;
    float h;

    T = (float)( mailnumber << 4 );
    Temp = scrsize.hi * ( (float)( Numremit << 4 ) / T );
    if ( Temp > scrsize.hi )
    {
        Temp = scrsize.hi;
    }
    mask->SetUV( 0, 23 );
    mask->SetSrcSize( 7, 7 );
    mask->SetDrawSize( scrsize.wid, Temp );
    x = laysize.wid - scrsize.wid - 3.0f;
    h = (float)( mailnumber - Numremit );
    moveY = ( scrsize.hi - Temp ) / h;
    Len = scrsize.hi - Temp;
    if ( mailNO == mailnumber - 1 )
    {
        y = 52.0f + Len;
    }
    else
    {
        y = 52.0f + moveY * (float)breakRemit;
    }
    mask->SetPos( x, y );
    mask->MakePacket( 0, 1 );
}

/*
================
MailList_control::SetLength
================
*/
void MailList_control::SetLength( int pos, int breakRemit, ccMailData *mail )
{
    float Len;
    float moveY;
    float y;
    float Temp;
    float x;
    float T;
    float h;

    T = (float)( mail->line << 4 );
    Temp = scrsize.hi * ( (float)( Numremit << 4 ) / T );
    if ( Temp > scrsize.hi )
    {
        Temp = scrsize.hi;
    }
    mask->SetUV( 0, 23 );
    mask->SetSrcSize( 7, 7 );
    mask->SetDrawSize( scrsize.wid, Temp );
    x = laysize.wid - scrsize.wid - 3.0f;
    h = (float)( mail->line - Numremit );
    moveY = ( scrsize.hi - Temp ) / h;
    Len = scrsize.hi - Temp;
    if ( pos + Numremit >= mail->line )
    {
        y = 52.0f + Len;
    }
    else
    {
        y = 52.0f + moveY * (float)breakRemit;
    }
    mask->SetPos( x, y );
    mask->MakePacket( 0, 1 );
}

/*
================
MailList_control::SetLength
================
*/
void MailList_control::SetLength( int pos, int breakRemit, ccReMailData *mail )
{
    float Len;
    float moveY;
    float y;
    float Temp;
    float x;
    float T;
    float h;

    T = (float)( mail->line << 4 );
    Temp = scrsize.hi * ( (float)( Numremit << 4 ) / T );
    if ( Temp > scrsize.hi )
    {
        Temp = scrsize.hi;
    }
    mask->SetUV( 0, 23 );
    mask->SetSrcSize( 7, 7 );
    mask->SetDrawSize( scrsize.wid, Temp );
    x = laysize.wid - scrsize.wid - 3.0f;
    h = (float)( mail->line - Numremit );
    moveY = ( scrsize.hi - Temp ) / h;
    Len = scrsize.hi - Temp;
    if ( pos + Numremit >= mail->line )
    {
        y = 52.0f + Len;
    }
    else
    {
        y = 52.0f + moveY * (float)breakRemit;
    }
    mask->SetPos( x, y );
    mask->MakePacket( 0, 1 );
}

/*
================
MailList_control::MoveLine
================
*/
void MailList_control::MoveLine()
{
    int SW;
    int Listremit;

    ChangePhotFlg = 0;
    SW = 0;
    if ( reflg == 0 && ( ccSys->pad[0].direct & saveData->assignPADok ) == 0 )
    {
        reflg = 1;
    }
    else if ( ccSys->pad[0].push & saveData->assignPADcancel )
    {
        pushflg = 0;
        pushcnt = 0;
    }
    if ( CurRepeat( 0x1000 ) )
    {
        SW = 2;
        ccSeOn( 6 );
        mailNO--;
        ChangePhotFlg = 1;
        if ( mailNO < 0 )
        {
            mailNO = mailnumber - 1;
            MinMax = mailNO - Numremit + 1;
            if ( MinMax < 0 )
            {
                MinMax = 0;
            }
        }
    }
    else if ( CurRepeat( 0x4000 ) )
    {
        ccSeOn( 6 );
        mailNO++;
        SW = 1;
        ChangePhotFlg = 1;
        if ( mailNO > mailnumber - 1 )
        {
            mailNO = 0;
            MinMax = 0;
        }
    }
    Listremit = mailnumber - ( MinMax + Numremit );
    if ( shiftRemit < mailNO - MinMax && SW == 1 && Listremit > 0 )
    {
        MinMax++;
    }
    if ( SW == 2 && MinMax > 0 && mailNO - UpRemit < MinMax )
    {
        MinMax--;
    }
}

/*
================
MailList_control::MoveLine
================
*/
void MailList_control::MoveLine( int &pos, int line )
{
    if ( reflg == 0 && ( ccSys->pad[0].direct & saveData->assignPADok ) == 0 )
    {
        reflg = 1;
    }
    else if ( ccSys->pad[0].push & saveData->assignPADcancel )
    {
        pushflg = 0;
        pushcnt = 0;
    }
    if ( CurRepeat( 0x1000 ) )
    {
        pos--;
        if ( 0 > pos )
        {
            pos = 0;
        }
        else
        {
            ccSeOn( 6 );
        }
    }
    else if ( CurRepeat( 0x4000 ) )
    {
        pos++;
        if ( pos + Numremit > line )
        {
            pos--;
        }
        else
        {
            ccSeOn( 6 );
        }
        if ( 0 > pos )
        {
            pos = 0;
        }
    }
}

/*
================
MailList_control::ReplyList
================
*/
int MailList_control::ReplyList( ccMailData *mail, int ResNo )
{
    ccReMailData *two;
    ccReMailData *one;

    one = &mail->oneRes;
    two = &mail->twoRes;
    reskanji[0].SetPos( 24.0f, 22.0f );
    reskanji[0].Disp( one->title, -1, 1.0f, 1.0f );
    reskanji[1].SetPos( 24.0f, 40.0f );
    ( &reskanji[0] + 1 )->Disp( two->title, -1, 1.0f, 1.0f );
    reskanji[2].SetPos( 24.0f, 58.0f );
    ( &reskanji[0] + 2 )->Disp( STR_NORES, -1, 1.0f, 1.0f );
    reskanji[3].SetPos( 10.0f, 5.0f );
    ( &reskanji[0] + 3 )->Disp( STR_SEL_REMAIL, -1, 1.0f, 1.0f );
    TimeAlphaCurDraw( 8, ResNo * 17 + 26, 1, resmask );
    return 0;
}

/*
================
MailList_control::CheckList
================
*/
void MailList_control::CheckList( int CheckNo )
{
    reskanji[0].SetPos( 10.0f, 10.0f );
    reskanji[0].Disp( STR_SEND_MAIL, -1, 1.0f, 1.0f );
    reskanji[1].SetPos( 24.0f, 28.0f );
    ( &reskanji[0] + 1 )->Disp( STR_YES, -1, 1.0f, 1.0f );
    reskanji[2].SetPos( 24.0f, 46.0f );
    ( &reskanji[0] + 2 )->Disp( STR_NO, -1, 1.0f, 1.0f );
    TimeAlphaCurDraw( 8, 49 - CheckNo * 17, 1, resmask );
}

/*
================
MailList_control::InfoWindow
================
*/
int MailList_control::InfoWindow()
{
    resLayer->SetViewFrameDesktop( 160.0f, 50.0f, ressize.wid, ressize.hi );
    InfoKanji->SetPos( 48.0f, 28.0f );
    InfoKanji->Disp( STR_NEWMAIL, -1, 1.0f, 1.0f );
    ResWindow( 0, 0 );
    resmask->SendPacket();
    counter++;
    return counter;
}

/*
================
MailList_control::InfoWindowEnd
================
*/
void MailList_control::InfoWindowEnd()
{
    resLayer->SetViewFrameDesktop( 200.0f, 150.0f, ressize.wid, ressize.hi );
    InfoKanji->SetPos( 72.0f, 30.0f );
    InfoKanji->Disp( STR_SEND_COMP, -1, 1.0f, 1.0f );
    ResWindow( 0, 0 );
}

/*
================
MailList_control::FlgCheck
================
*/
int MailList_control::FlgCheck( ccMailData *flgmail )
{
    switch ( flgmail->reFlg )
    {
    case 0:
        MailMode = 2;
        break;
    case 1:
        MailMode = 3;
        break;
    }
    return flgmail->reFlg;
}

// __sinit_mailer.cpp: the compiler's static initializer for this unit's globals

