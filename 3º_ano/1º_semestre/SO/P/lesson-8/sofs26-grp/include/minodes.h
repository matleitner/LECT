#pragma once

/**
 * \file
 * \brief Functions to manage the state of inodes
 *   An inode may be in one of the following states:
 *   - in-use -- associated with a file
 *   - free -- not in-use and cleaned; the corresponding bit in the inode map is at zero
 *   - deleted -- not in-use and not cleaned; its reference (number) is in the deleted inode queue
 *
 *   The functions available in this module implement transitions betweem these states.
 * 
 *  \author Artur Pereira 2008-2009, 2016-2026
 *  \author Miguel Oliveira e Silva 2009, 2017
 *  \author António Rui Borges - 2010-2015
 *
 */

#include "mdisk.h"

#include <inttypes.h>

namespace sofs26
{

    /**
     * \defgroup minodes minodes
     * \brief \c sofs26 Manage the state of inodes
     * @{ 
     */

    /* *************************************************** */

    /**
     * \anchor soAllocInode
     *
     *  \brief Allocate a free inode.
     *  \ingroup minodes
     *
     *  \details
     *  An inode is retrieved from the bitmap of free inodes, if possible. 
     *  
     *  The following must be considered:
     *  - The inode map data structure (\ref SOInodeMap) of the superblock must be circularly searched and updated:
     *    - starting at the bit position pointed to by the \c idx field
     *    - looking for the first bit at zero
     *    - putting it at one and returning its index, which corresponds to the inode number
     *  - Returns \ref UndefInodeReference if there is no free inodes, 
     *    even if the deleted queue is not empty. 
     *
     *  \return the number (reference) of the inode allocated or \ref UndefInodeReference
     *
     *  \difficulty 3 (medium-low)
     *
     */
    uint16_t soAllocInode();

    /* *************************************************** */

    /**
     * \anchor soFreeInode
     *
     *  \brief Free the referenced inode.
     *  \ingroup minodes
     *
     * \details
     *  The inode is cleared and inserted into the bitmap of free inodes.
     *
     *  The following must be considered:
     *  - the corresponding bit of the inode map (\ref SOInodeMap) is put at zero.
     *  - inode's \c mode, \c owner and \c group fields are put at 0 
     *
     *  \throw EINVAL if inode number is not valid.
     *
     *  \difficulty 3 (medium-low)
     *
     *  \param [in] in number (reference) of the inode to be freed
     *
     */
    void soFreeInode(uint16_t in);

    /* *************************************************** */

    /**
     * \anchor soDeleteInode
     *
     *  \brief Try to insert an inode into the queue of deleted inodes
     *  \ingroup minodes
     *
     * \details
     *  The inode is inserted into the queue of deleted inodes, if possible.
     *
     *  The following must be considered:
     *  - If the deleted queue is full, do nothing and return false
     *  - The type bits of the inode's \ref mode field must be complemented (mask \c S_IFMT may be useful)
     *  - The inode reference must be inserted into the deleted queue
     *    (remember that the queue is managed in a circular way)
     *
     *  \throw EINVAL if inode number is not valid.
     *
     *  \difficulty 3 (medium-low)
     *
     *  \param [in] in number (reference) of the inode to be deleted
     *  \return \c true if deletion was done; \c false otherwise
     *
     */
    bool soDeleteInode(uint16_t in);

    /* *************************************************** */

    /**
     * \anchor soUndeleteInode
     *
     *  \brief Remove oldest inode from the queue of deleted (hidden) inodes
     *  \ingroup minodes
     *
     * \details
     *  The following must be considered:
     *  - if the queue is empty, do nothing and return \ref UndefInodeReference
     *  - remove oldest inode from queue and return its reference
     *  - even if funcionally not necessary, fill the removed position with \ref UndefInodeReference
     *
     *  \difficulty 3 (medium-low)
     *
     *  \return number of inode retrieved from queue or \ref UndefInodeReference
     *
     *  \note
     *  When calling a function of any layer, the version with prefix \b so should be used,
     *    not the one with prefix \b grp or \b bin.
     *
     */
    uint16_t soUndeleteInode();

    /* ***************************************** */
    /* ***************************************** */

    /**
     * \anchor soOpenInode
     * \brief open inode
     * \ingroup minodes
     *
     * \details
     * - If inode is already open, just increment usecount;
     * - Otherwise, transfer the inode from disk and put usecount at 1
     * - Error codes \c EINVAL or \c EMFILE should be thrown if applicable (\see man eerno)
     *
     * \param in the number of the inode to open
     * \return inode handler
     */
    uint16_t soOpenInode(uint16_t in);

    /* ***************************************** */

    /**
     * \anchor soCloseInode
     * \brief Close an open inode
     * \ingroup minodes
     *
     * \details
     * Decrement usecount of given inode,
     * releasing node if 0 is reached.
     *
     * \param ih inode handler
     */
    void soCloseInode(uint16_t ih);

    /* ***************************************** */

    /**
     * \anchor soGetInode
     * \brief Lock access and return pointer to an open inode node
     * \ingroup minodes
     *
     * \details
     *   Get mutually exclusive access to an open inode.
     *
     * \param ih inode handler
     * \param caller name of the function calling this one
     * \return pointer to the open inode
     */
    SOInodeNode *soGetInode(uint16_t ih, const char *caller);

    /* ***************************************** */

    /**
     * \anchor soReleaseInode
     * \brief Release access to an open inode
     * \ingroup minodes
     * \details
     *   Release access to an open inode
     * \param ih inode handler
     * \param caller name of the function calling this one
     */
    void soReleaseInode(uint16_t ih, const char *caller);

    /* *************************************************** */
    /** @} close group minodes */
    /* *************************************************** */

};

