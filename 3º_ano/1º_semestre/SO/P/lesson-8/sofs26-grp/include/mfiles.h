/**
 *  \file 
 *  \brief Functions to manage files and file clusters
 *
 *  File clusters are data clusters associated to a file (inode).
 *
 *  \author Artur Pereira - 2008-2009, 2016-2020
 *  \author Miguel Oliveira e Silva - 2009, 2017
 *  \author António Rui Borges - 2010-2015
 *
 *  \remarks In case an error occurs, every function throws an SOException
 */
#pragma once

#include <inttypes.h>
#include <fcntl.h>
#include <unistd.h>

namespace sofs26
{
    /**
     * \defgroup mfiles mfiles
     * \brief \c sofs26 Manage files
     * @{ 
     */

    /* *************************************************** */

    /** \anchor soNewFile
     *
     *  \brief Create a new file.
     *  \ingroup mfiles
     *  \details An inode is retrieved from the list of free inodes or the queue of deleted inodes
     *    and properly initialized.
     * 
     *  The following must be considered:
     *  - \c type must be one of S_IFREG, S_IFDIR, S_IFLNK
     *  - \c perm must be a number in the range 0 and 0777, representing the permissions
     *  - if there are free inodes, one is used (\ref soAllocInode)
     *  - if there is no free but there are deleted inodes,
     *    the oldest deleted must be cleaned and used
     *  - after this operation, \ref mode must reflect the given \c type and \c perm (bitwise or)
     *  - \c owner and group are given by system calls \c getuid and \c getgid, respectively
     *
     *  \throws EINVAL if \c type is not valid.
     *  \throws EINVAL if \c perm is not valid.
     *  \throws ENOSPC if there are no free or deleted inodes.
     *
     *  \param [in] type the inode's type
     *  \param [in] perm the inode's permissions 
     *  \return the number (reference) of the inode assigned to the file
     *
     * \difficulty 3 (medium-low)
     *
     * \note
     * When calling a function of any layer, the version with prefix \b so should be used,
     *   not the one with prefix \b grp or \b bin.
     */
    uint16_t soNewFile(uint16_t type, uint16_t perm);

    /* *************************************************** */

    /** \anchor soDeleteFile
     *
     *  \brief transfer inode's reference to the deleted queue.
     *  \ingroup mfiles
     *  \details The inode is inserted into the queue of deleted inodes, keeping all its data.
     * 
     *  The following must be considered:
     *  - if the queue of deleted inode is full, 
     *    the oldest inode there must retrieved, cleaned and freed
     *  - the given inode reference must be inserted into the queue 
     *
     *  \throws EINVAL if \c in is not valid (through \ref soDeleteInode)
     *
     *  \param [in] in number (reference) of inode to be removed
     *
     * \difficulty 3 (medium-low)
     *
     * \note
     * When calling a function of any layer, the version with prefix \b so should be used,
     *   not the one with prefix \b grp or \b bin.
     */
    void soDeleteFile(uint16_t in);

    /* *************************************************** */

    /**
     *  \anchor soGetFileCluster
     *
     *  \brief Get the data cluster number corresponding to the given file cluster number
     *  \ingroup mfiles
     *
     *  \details
     *  The following must be considered:
     *  - the file cluster number (fcn) is the number of a block from the file (inode) point of view,
     *    0 representing the first block, 1 the second, and so forth
     *  - the cluster number corresponding to fcn is given by d[fcn], 
     *    noting, that array d[.] is only partially stored in the inode
     *  - \ref UndefClusterReference is a valid return value
     *  .
     *
     *  \throws EINVAL if \c ih is not a valid handler of a open inode
     *  \throws EINVAL if \c fcn is not a valid file cluster number
     *
     *  \param [in] ih inode handler
     *  \param [in] fcn file cluster number
     *  \return the number of the corresponding cluster
     *
     * \difficulty 4 (medium)
     *
     *  \note When calling a function of any layer, the version with prefix \b so should be used,
     *     not the one with prefix \b grp or \b bin.
     */
    uint32_t soGetFileCluster(int ih, uint32_t fcn);

    /* *************************************************** */

    /**
     * \anchor soAddFileCluster
     *
     * \brief Associate a cluster to the given file cluster position
     * \ingroup mfiles
     *
     * \details
     *  The following must be considered:
     *  - the file cluster number (fcn) is the number of a block from the file (inode) point of view,
     *    0 representing the first block, 1 the second, and so forth
     *  - the cluster number corresponding to fcn is given by d[fcn], 
     *    noting, that array d[.] is only partially stored in the inode
     *  - depending on the situation, 1, 2, or 3 clusters may be allocated
     *
     * \sa \ref soAllocCluster
     *
     *  \throws EINVAL if \c ih is not a valid handler of a open inode
     *  \throws EINVAL if \c fcn is not a valid file cluster number
     *  \throws ESTALE if already exists a valid cluster assigned to the given file cluster position
     *
     * \param [in] ih inode handler
     * \param [in] fcn file cluster number to be allocated
     * \return the number of the cluster now associated to the given file cluster position
     *
     * \difficulty 6 (high)
     *
     * \note
     * When calling a function of any layer, the version with prefix \b so should be used,
     *   not the one with prefix \b grp or \b bin.
     */
    uint32_t soAddFileCluster(int ih, uint32_t fcn);

    /* *************************************************** */

    /**
     * \anchor soDeleteFileClusters
     *
     * \brief Delete all file clusters from the given position on.
     * \ingroup mfiles
     * \details
     *  The following must be considered:
     *  - the file cluster number (fcn) is the number of a block from the file (inode) point of view,
     *    0 representing the first block, 1 the second, and so forth
     *  - the cluster number corresponding to fcn is given by d[fcn], 
     *    noting, that array d[.] is only partially stored in the inode
     *  - an inode can have \e holes, meaning references equal to \ref UndefClusterReference
     *    may appear between others that aren't
     *  - clusters used to store references that become empty must be also freed too
     *  - clusters used to store references changed, even if they become empty 
     *    (all entries equal to \ref UndefClusterReference), must be saved
     *
     * \sa \ref soFreeCluster
     *
     *  \throws EINVAL if \c ih is not a valid handler of a open inode 
     *
     * \param [in] ih inode's handler
     * \param [in] ffcn first file cluster number to be freed
     *
     * \difficulty 7 (very-high)
     *
     * \note
     * When calling a function of any layer, the version with prefix \b so should be used,
     *   not the one with prefix \b grp or \b bin.
     */
    void soDeleteFileClusters(int ih, uint32_t ffcn);

    /* *************************************************** */

    /**
     * \anchor soReadFileCluster
     *
     * \brief Read a file cluster.
     * \ingroup mfiles
     *
     * \details
     *   A cluster of data from the file associated to the given inode is read into the buffer pointed to by \c buf
     *
     *  The following must be considered:
     *  - if the referred file cluster has not been allocated yet 
     *    (reference equal to \ref UndefClusterReference),
     *    the returned data will consist of a byte stream filled with the
     *    null character (ascii code 0);
     *
     * \sa \ref soGetFileCluster, \ref soReadCluster
     *
     *  \throws EINVAL if \c ih is not a valid handler of a open inode (through \ref soGetFileCluster)
     *  \throws EINVAL if \c ih is not a valid file cluster number (through \ref soGetFileCluster)
     *
     * \pre \c buf is a valid pointer to a memory portion,
     *   at least cluster size bytes long, where the user has write permissions.
     *
     * \param [in] ih inode handler
     * \param [in] fcn file cluster number
     * \param [in] buf pointer to the buffer where data must be read into
     *
     * \difficulty 2 (low)
     *
     * \note
     * When calling a function of any layer, the version with prefix \b so should be used,
     *   not the one with prefix \b grp or \b bin.
     */
    void soReadFileCluster(int ih, uint32_t fcn, void *buf);

    /* *************************************************** */

    /**
     * \anchor soWriteFileCluster
     *
     * \brief Write a file cluster.
     * \ingroup mfiles
     *
     * \details
     *   A cluster of data in written to the file associated to the given inode
     *
     *  The following must be considered:
     *  - if the referred block has not been allocated yet,
     *    it should be allocated now so that the data can be stored as its contents
     *
     * \sa \ref soGetFileCluster, \ref soAddFileCluster, \ref soWriteCluster
     *
     *  \throws EINVAL if \c ih is not a valid handler of a open inode (through \ref soGetFileCluster)
     *  \throws EINVAL if \c ih is not a valid file cluster number (through \ref soGetFileCluster)
     *
     * \pre \c buf is a valid pointer to a memory portion,
     *   at least cluster size bytes long, where the user has read permissions.
     *
     * \param [in] ih inode handler
     * \param [in] fcn file cluster number
     * \param [in] buf pointer to the buffer containing data to be written
     *
     * \difficulty 2 (low)
     *
     * \note
     * When calling a function of any layer, the version with prefix \b so should be used,
     *   not the one with prefix \b grp or \b bin.
     */
    void soWriteFileCluster(int ih, uint32_t fcn, void *buf);

    /* *************************************************** */
    /** @} close group mfiles */
    /* *************************************************** */

};

