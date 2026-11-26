#pragma once

/**
 *  \file 
 *  \brief Definition of the superblock's data types.
 *
 *  \author Artur Pereira - 2008-2009, 2016-2026
 *  \author Miguel Oliveira e Silva - 2009, 2017
 *  \author António Rui Borges - 2010-2015
 */

#include "constants.h"

#include <inttypes.h>

namespace sofs26
{
    /** 
     * \defgroup superblock superblock
     * \ingroup core
     * \brief The superblock's data types
     *  \details
     *    The superblock is composed of 5 data structures, that together 
     *    fulfill the \c BlockSize bytes of raw block number 0.
     *    - The first structure is the \c SOSuperblockHeader,
     *      which contain global data.
     *    - The second structure is the \c SOInodeMap,
     *      a bitmap that maps bits to inode numbers, indicating which of them are free.
     *      Its size in bytes is given by sizeof(SOInodeMap) + iMapLen * sizeof(uint16_t).
     *    - The third structure is the \c SOInodeQueue,
     *      a queue of deleted inodes, managed as a circular FIFO.
     *      Its size in bytes is given by sizeof(SOInodeQueue) + iQueueLen * sizeof(uint16_t).
     *    - The forth and fifth are \c SOClusterQueue,
     *      caches for cluster references.
     *      The size in bytes of each is given by sizeof(SODataQueueQueue) + cQueueLen * sizeof(uint32_t).
     *    - Apart from the first, the sizes of the other structures depend on the total 
     *      number of blocks and the total number of inodes, being defined at formatting time.
     * @{ 
     */

    /**
     * \anchor SOInodeMap
     * \brief Structure to hold the inode bitmap
     * \details
     * - All inodes are represented, including inode number 0, which is never free
     * - Inode 0 is represented by bit 0 (LSB) of map[0], and so forth
     * - A 0 means the corresponding inode is free, and 1 it is in-use or deleted.
     */
    struct SOInodeMap
    {
        uint16_t idx;       ///< bit position where to start searching for a free inode
        uint16_t map[0];    ///< the bitmap, whose actual size depends on \c iTotal
    };

    /**
     * \brief Structure to hold references to deleted inodes
     * \details
     *   When an inode is deleted, it is not immediately freed.
     *   Instead, it is added to a list of deleted inodes, allowing for a recovery procedure.
     *   Possible, later on, a deleted inode will be freed.
     *   When it happens, its reference is removed from this queue and the inode is freed
     *   This list is managed in a circular way.
     */
    struct SOInodeQueue
    {
        uint16_t cnt;       ///< number of inode references in queue
        uint16_t head;      ///< index of oldest inode reference in queue
        uint16_t queue[0];  ///< the queue, whose actual size is defined at formatting time
    };

    /** 
     * \brief Structure to hold references to free clusters
     * \details
     *   Free clusters are kept in FIFO list, sorted by time of insertion.
     *   This list may be distributed along the disk: 
     *   it starts in a \c SOClusterQueue structure (known as the head queue), 
     *   then it continues, if necessary, in one or more clusters, 
     *   and ends in another \c SOClusterQueue structure (known as the tail queue).
     */
    struct SOClusterQueue
    {
        uint32_t qIdx;      ///< index of first free/occupied cell in the queue 
        uint32_t cRef;      ///< reference to a cluster with references to free clusters
        uint32_t cIdx;      ///< index of first free/occupied cell in the referenced cluster 
        uint32_t queue[0];  ///< the queue, whose actual size is defined at formatting time
    };

    /** \brief Definition of global meta data
     *  \anchor SOSuperblockHeader
     */
    struct SOSuperblockHeader
    {
        /** \brief magic number - file system identification number */
        uint16_t magic;

        /** \brief version number */
        uint8_t version;

        /** \brief volume name */
        char name[PARTITION_NAME_LEN + 1];

        /** \brief total number of blocks in the device */
        uint32_t nTotal;

        /** \brief cluster size in blocks */
        uint8_t cLen;

        /* Inodes' metadata */

        uint16_t iTotal;        ///< total number of inodes
        uint16_t itSize;        ///< number of blocks of the inode table
        uint16_t iFree;         ///< number of free inodes
        uint16_t iMapLen;      ///< actual length of the \c map member of the \c SOInodeMap structure
        uint16_t iQueueLen;    ///< actual length of the \c queue member of the \c SOInodeQueue structure

        /* Data clusters' metadata */

        uint32_t cTotal;       ///< total number of clusters
        uint32_t cFree;        ///< number of free clusters \anchor cFree
        uint32_t cQueueLen;   ///< actual length of the \c queue field of \c SOClusterQueue structures
    };

    /** @} */

};

