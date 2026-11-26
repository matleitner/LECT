#pragma once

/**
 *  \file
 *  \brief aggregation of core header files
 *
 *  \author Artur Pereira - 2016-2020
 */

/** \defgroup core core
 *  \brief Core constants and core data types
 */

/** 
 * \defgroup superblock superblock
 * \ingroup core
 * \brief The \c SOSuperblockHeader data type
 *
 * \defgroup inode inode
 * \ingroup core
 * \brief The \c SOInode data type
 *
 * \defgroup dirslot dirslot
 * \ingroup core
 * \brief The \c SODirectoryEntry data type
 *
 * \defgroup exception exception
 * \ingroup core
 * \brief \c The sofs26 exception data type
 */

#include "dbc.h"
#include "constants.h"
#include "exception.h"
#include "probing.h"
#include "binselection.h"
#include "superblock.h"
#include "inode.h"
#include "directory.h"
#include "rawdisk.h"

