/**
 * 
 *
 * \defgroup testtool testtool
 * \ingroup devtools
 * 
 * \brief The intermediate functions (\ref ilayer "ILayer") test tool
 * 
 * \details
 *   A menu driven test tool, allowing for testing the intermediate functions.
 */

/*
 *  \author Artur Pereira 2007-2009, 2016-2020
 *  \author Miguel Oliveira e Silva 2009, 2017
 *  \author António Rui Borges - 2010--2015
 *
 */
#pragma once

#include <stdio.h>

extern const char *devname;

extern char *progDir;

extern int quiet;

/* msgs */
void promptMsg(const char *fmt, ...);
void resultMsg(const char *fmt, ...);
void errorMsg(const char *fmt, ...);
void errnoMsg(int en, const char *fmt, ...);
void fPurge(FILE * fin);

/* core */
void ttNotImplemented();
void ttSetProbeIDs();
void ttAddProbeIDs();
void ttRemoveProbeIDs();
void ttPrintProbeIDs();
void ttCreateDisk();
void ttFormatDisk();
void ttShowBlock();
void ttSetBinIDs();
void ttAddBinIDs();
void ttRemoveBinIDs();
void ttPrintBinIDs();

/* inodeattrs */
//void setInodeSize();
//void setInodeAccess();
//void changeInodeOwnership();
//void checkInodeAccess();
//void decInodeLnkcnt();
//void incInodeLnkcnt();

/* mdisk stuff */
void ttSyncDisk();
void ttAcquireSuperblock();
void ttAcquireInodeTable();
void ttAcquireClusterZone();
void ttReleaseSuperblock();
void ttReleaseInodeTable();
void ttReleaseClusterZone();

/* inodes stuff */
void ttAllocInode();
void ttFreeInode();
void ttDeleteInode();
void ttUndeleteInode();
void ttOpenInode();
void ttCloseInode();
void ttGetInode();
void ttReleaseInode();

/* mclusters stuff */
void ttAllocCluster();
void ttFreeCluster();
void ttReplenishFromCluster();
void ttReplenishFromSuperblock();
void ttDeplete();
void ttReadCluster();
void ttWriteCluster();
void ttGetClusterSize();

/* mfiles stuff */
void ttNewFile();
void ttDeleteFile();
void ttGetFileCluster();
void ttAddFileCluster();
void ttDeleteFileClusters();
void ttReadFileCluster();
void ttWriteFileCluster();

/* mdirs stuff */
void ttGetDirentry();
void ttAddDirentry();
void ttDeleteDirentry();
void ttRenameDirentry();
void ttCheckDirectoryEmptiness();
void ttTraversePath();

