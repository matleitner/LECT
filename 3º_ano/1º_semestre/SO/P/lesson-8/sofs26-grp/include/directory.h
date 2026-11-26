#pragma once 
/**
 *  \file
 *  \brief Definition of the directory entry data type.
 *
 *  \author Artur Pereira - 2008-2009, 2016-2020
 *  \author Miguel Oliveira e Silva - 2009, 2017
 *  \author António Rui Borges - 2010-2015
 */

#include "constants.h"

#include <inttypes.h>

namespace sofs26
{
    /** 
     * \anchor soDirectoryEntry
     * \brief Definition of the directory entry data type. 
     * \ingroup datatypes
     * \details
     *   A directory entry is a fixed-size data type composed of 
     *   space for a string and an inode number.
     *   It allows to implement the typical hierarchical view of a disk content.
     */
    struct SODirectoryEntry
    {
        /** \brief the associated inode number */
        uint16_t inode;

        /** \brief buffer to hold the name of a directory entry */
        char name[FILENAME_MAXLEN+1];
    };

};

