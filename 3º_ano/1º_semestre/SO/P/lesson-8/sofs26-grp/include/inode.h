#pragma once 

/**
 *  \file
 *  \brief Definition of the inode data type.
 *
 *  \author Artur Pereira - 2008-2009, 2016-2026
 *  \author Miguel Oliveira e Silva - 2009, 2017
 *  \author António Rui Borges - 2010-2015
 */

#include <inttypes.h>

namespace sofs26
{

    /**
     * \defgroup inode inode
     * \ingroup core
     * \brief The \c SOInode data type
     * @{
     */

/** \brief number of direct cluster references in the inode */
#define N_DIRECT 4

/** \brief number of single indirect cluster references in the inode */
#define N_INDIRECT 2

/** \brief number of double indirect cluster references in the inode */
#define N_D_INDIRECT 2

/** \brief Definition of the inode data type. */
struct SOInode
{
    /** \brief inode mode: it stores the file type and permissions.
     * \anchor mode
     *  \see man 7 inode
     */
    uint16_t mode;

    /** \brief link count: number of hard links (directory entries) pointing to the inode */
    uint16_t lnkCnt;

    /** \brief user ID of the file owner \anchor owner */
    uint32_t owner;

    /** \brief group ID of the file owner \anchor group */
    uint32_t group;

    /** \brief file size in bytes: */
    uint32_t size;

    /** \brief cluster count: total number of cluster used by the file 
     * - it includes data and reference clusters */
    uint32_t cCnt;

    /** \brief access time: time of last access to file data or meta-data */
    uint32_t aTime;

    /** \brief modification time: time of last change to file data */
    uint32_t mTime;

    /** \brief change time: time of last change to file meta-data */
    uint32_t cTime;

    /** \brief direct references to the first clusters with file's data */
    uint32_t d[N_DIRECT];

    /** \brief references to clusters(s) that extend the \c d array */
    uint32_t i1[N_INDIRECT];

    /** \brief references to clusters(s) that extends the \c i1 array */
    uint32_t i2[N_D_INDIRECT];
};

/** @} */

};

