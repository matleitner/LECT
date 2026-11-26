#pragma once

/**
 *  \file
 *  \brief Some sofs26 global constants 
 *
 *  \author Artur Pereira - 2016-2026
 */

#include <stdint.h>

/** \defgroup constants constants 
 * \brief Core constants
 * \ingroup core
 */

/** @{ */

/** \brief sofs26 magic number */
#define MAGIC_NUMBER 0x50F5

/** \brief sofs26 version number */
#define VERSION_NUMBER 0x26

/** \brief maximum length of volume name */
#define PARTITION_NAME_LEN 19

/** \brief minimum number of blocks of a disk */
#define MIN_N_TOTAL 100

/** \brief block size (in bytes) */
#define BlockSize 1024U

/** \brief number of inodes per block \anchor IPB */
#define IPB (BlockSize / sizeof(sofs26::SOInode))

/** \brief number of references per block \anchor RPB */
#define RPB (BlockSize / sizeof (uint32_t))

/** \brief number of direntries per block \anchor DPB */
#define DPB (BlockSize / sizeof(sofs26::SODirectoryEntry))

/** \brief null reference to a cluster \anchor UndefClusterReference */
#define UndefClusterReference 0xFFFFFFFF

/** \brief null reference to an inode \anchor UndefInodeReference */
#define UndefInodeReference 0xFFFF

/** \brief maximum length of a file name (in characters) \anchor FILENAME_MAXLEN */
#define FILENAME_MAXLEN 29

/** \brief maximum number of open inodes */
#define INODE_TABLE_CACHE_LEN 64

/** \brief length of the cluster buffer cache */
#define CLUSTER_BUFFER_CACHE_LEN 128

/** @} */

