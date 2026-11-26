#pragma once

/**
 * \file
 * \brief sofs26 disk manipulation layer (\c mdisk)
 */

#include "core.h"

#include <inttypes.h>

namespace sofs26
{

    /**
     * \defgroup mdisk mdisk
     * \brief Disk manipulation layer 
     * \details 
     *   This layer is used to prevent higher level functions
     *   from access disk blocks at raw level.
     */
    
// ========================================================================== //

    /**
     * \anchor SOSuperblockCache
     * \brief Data structure to manage the copy in memory of the superblock
     * \ingroup mdisk
     * \details
     *   A unique copy of the superblock must exist im memory at any time.
     *   However, different processes can acess the superblock.
     *   This data structure is used to control this feature.
     */
    typedef struct SOSuperblockCache
    {
        bool locked;
        bool dirty;
        uint8_t buf[BlockSize];
        SOSuperblockHeader *header;
        SOInodeMap *inodeMap;
        SOInodeQueue *inodeQueue;
        uint32_t cSize;         ///< size in bytes of a cluster (for convenince)
        SOClusterQueue *headCache;
        SOClusterQueue *tailCache;
    } SOSuperblockCache;

// ========================================================================== //

    /**
     * \anchor SOInodeNode
     * \brief Data structure to represent an inode node in the inode table cache
     * \ingroup mdisk
     * \details
     *   A unique copy of any inode must exist in memory at any time.
     *   However, different processes can acess the same inode.
     *   This data structure is used to control this feature.
     */
    typedef struct SOInodeNode
    {
        bool locked;         ///< flag indicating if the inode node is locked
        bool dirty;          ///< flag indicating if the inode is dirty
        uint8_t usecnt;      ///< number of current openings
        uint16_t in;         ///< inode number
        SOInode inode;       ///< copy in memory of an inode (may be dirty)
        SOInodeNode *cNext;      ///< pointer to the next node in chronological order of access
        SOInodeNode *cPrev;      ///< pointer to the previous node in chronological order of access
        SOInodeNode *nNext;      ///< pointer to the next node in numerical order
        SOInodeNode *nPrev;      ///< pointer to the previous node in numerical order
    } SOInodeNode;

    /**
     * \anchor SOInodeTableCache
     * \brief Data structure to manage the inode table cache
     * \ingroup mdisk
     * \details
     *   A unique copy of any inode must exist in memory at any time.
     *   However, different processes can acess the same inode.
     *   This data structure is used to control this feature.
     *   It also limits the maximum number of inodes that may be open at the same time
     */
    typedef struct 
    {
        bool locked;         ///< flag indicating if the inode table cache is locked
        uint16_t oCnt;       ///< number of nodes with open inodes
        SOInodeNode *cHead;      ///< pointer to the earliest node in inverse chronological order of access
        SOInodeNode *cTail;      ///< pointer to the oldest node in inverse chronological order of access
        SOInodeNode *nHead;      ///< pointer to the first node in numerical order
        SOInodeNode *nTail;      ///< pointer to the last node in numerical order
        SOInodeNode node[INODE_TABLE_CACHE_LEN];
    } SOInodeTableCache;

// ========================================================================== //

    /**
     * \anchor SOClusterNode
     * \brief Data structure to manage a cluster node of the cluster zone cache
     * \ingroup mdisk
     * \details
     */
    typedef struct SOClusterNode
    {
        bool dirty;         ///< flags indicating the corresponding cluster is dirty
        uint32_t cn;        ///< cluster number
        uint8_t *buf;       ///< pointer to buffer where a cluster is/can be stored
        SOClusterNode *cNext;      ///< pointer to the next node in chronological order of access
        SOClusterNode *cPrev;      ///< pointer to the previous node in chronological order of access
        SOClusterNode *nNext;      ///< pointer to the next node in numerical order
        SOClusterNode *nPrev;      ///< pointer to the previous node in numerical order
    } SOClusterNode;

    /**
     * \anchor SOClusterZoneCache
     * \brief Data structure to manage a cluster node of the cluster zone cache
     * \ingroup mdisk
     * \details
     *   ...
     */
    typedef struct
    {
        bool locked;        ///< flags indicating the cluster zone cache is locked
        SOClusterNode *cHead;      ///< pointer to the earliest node in inverse chronological order of access
        SOClusterNode *cTail;      ///< pointer to the oldest node in inverse chronological order of access
        SOClusterNode *nHead;      ///< pointer to the first node in numerical order
        SOClusterNode *nTail;      ///< pointer to the last node in numerical order
        uint32_t cLen;      ///< size in blocks of a cluster (for convenince)
        uint32_t cSize;      ///< size in bytes of a cluster (for convenince)
        uint32_t czSeek;     ///< block offset to the initial of the cluster zone (for convenince)
        struct SOClusterNode node[CLUSTER_BUFFER_CACHE_LEN];
    } SOClusterZoneCache;

// ========================================================================== //
// ========================================================================== //

    /**
     * \brief Support data structure of the \c mdisk module
     */
    extern bool sofs26IsOpen;      ///< flag indicating if the sofs26 disk is open
    extern SOSuperblockCache *sbCache;  // pointer to the open superblock
    extern SOInodeTableCache *itCache;    ///< pointer to the inode table cache
    extern SOClusterZoneCache *czCache;  ///< pointer to the cluster zone cache

// ========================================================================== //

    /**
     * \anchor soOpenDisk
     * \brief Open sofs26 disk
     * \ingroup mdisk
     *
     * \details
     *   Open disk at raw level and then initialize the \c mdisk module
     *   This means initialize the internal variables supporting the module
     *  \param devname path to the file format as sofs26
     */
    void soOpenDisk(const char *devname);

    /* ***************************************** */

    /**
     * \anchor soSyncDisk
     * \brief Sync sofs26 disk
     * \ingroup mdisk
     *
     * \details
     *   Synchronize the contents of the disk caches with the disk
     */
    void soSyncDisk();

    /* ***************************************** */

    /**
     * \anchor soCloseDisk
     * \brief Close sofs26 disk
     * \ingroup mdisk
     *
     * \details
     *   Close the sofs26's after syncing the caches
     */
    void soCloseDisk();

    /* ***************************************** */
    /* ***************************************** */

    /**
     * \anchor soAcquireSuperblock
     * \brief Get exclusive access to the superblock cache
     * \ingroup mdisk
     * \param caller name of the function calling this one
     */
    SOSuperblockCache *soAcquireSuperblock(const char* caller);

    /* ***************************************** */

    /**
     * \anchor soReleaseSuperblock
     * \brief Release access to superblock
     * \ingroup mdisk
     * \param caller name of the function calling this one
     */
    void soReleaseSuperblock(const char* caller);

    /* ***************************************** */

    /**
     * \anchor soAcquireInodeTable
     * \brief Get exclusive access to the inode table cache
     * \ingroup mdisk
     * \param caller name of the function calling this one
     */
    SOInodeTableCache *soAcquireInodeTable(const char* caller);

    /* ***************************************** */

    /**
     * \anchor soReleaseInodeTable
     * \brief Release access to superblock
     * \ingroup mdisk
     * \param caller name of the function calling this one
     */
    void soReleaseInodeTable(const char* caller);

    /* ***************************************** */

    /**
     * \anchor soAcquireClusterZone
     * \brief Get exclusive access to the inode table cache
     * \ingroup mdisk
     * \param caller name of the function calling this one
     */
    SOClusterZoneCache *soAcquireClusterZone(const char* caller);

    /* ***************************************** */

    /**
     * \anchor soReleaseClusterZone
     * \brief Release access to superblock
     * \ingroup mdisk
     * \param caller name of the function calling this one
     */
    void soReleaseClusterZone(const char* caller);

    /* ***************************************** */
    /* ***************************************** */

};

