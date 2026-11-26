/**
 * \file 
 * \brief Functions to manage directory entries
 *
 * \author Artur Pereira 2008-2009, 2016-2020
 * \author Miguel Oliveira e Silva 2009, 2017
 * \author António Rui Borges - 2012-2015
 *
 * \remarks In case an error occurs, every function throws an SOException
 */
#pragma once

#include <inttypes.h>

namespace sofs26
{

    /**
     * \defgroup mdirs mdirs
     * \brief \c sofs26 Manage directory entries
     * @{ 
     */

    /* ******************************************************************* */

    /**
     * \anchor soTraversePath
     *
     * \brief Get the inode associated to a given path
     * \ingroup mdirs
     *
     * \details
     *   The directory hierarchy of the file system is traversed to find
     *   an entry whose name is the rightmost component of the given path
     *
     *  The following must be considered:
     *  - every components of the path, with the exception of the rightmost one, 
     *    must be a directory
     *  - the user must have traverse (x) permission on every components of the path, 
     *    with exception of the rightmost one.
     *
     *  \difficulty 4 (medium)
     *
     * \sa \ref soGetDirentry
     *
     * \pre \c path is an absolute path
     * \pre \c path does not contain symbolic links
     *
     * \throws ENOTDIR if one of the \c path components, with the exception of the rightmost one,
     *   is not a directory
     * \throws EACCES if the process that calls the operation does not have traverse
     *   (x) permission on a component of the path, with
     *   exception of the rightmost one
     *
     * \param [in] path the path to be traversed
     * \return the corresponding inode number
     *
     * \note
     *   When calling a function of any layer, the version with prefix \b so should be used,
     *   not the one with prefix \b grp or \b bin.
     *
     */
    uint16_t soTraversePath(char *path);

    /* ************************************************** */

    /**
     * \anchor soGetDirentry
     *
     * \brief Get the inode number associated to a given name
     * \ingroup mdirs
     *
     * \details
     *   The directory contents, seen as an array of directory entries,
     *   is searched for an entry whose name matches the given one.
     *
     *  The following must be considered:
     *  - 
     *  .
     *
     *  \difficulty 5 (medium-high)
     *
     * \pre \c pih is a valid inode handler of a directory where the user has read access
     * \pre \c name is a valid <em>base name</em> (it doesn't contain '/')
     *
     * \param [in] pih inode handler of the parent directory
     * \param [in] name the name of the entry to be searched for
     * \return the corresponding inode number or UndefInodeReference, if \c name doesn't exist
     *
     * \note
     *   When calling a function of any layer, the version with prefix \b so should be used,
     *   not the one with prefix \b grp or \b bin.
     */
    uint16_t soGetDirentry(int pih, const char *name);

    /* ************************************************** */

    /**
     * \anchor soAddDirentry
     *
     * \brief Add a new entry to the parent directory.
     * \ingroup mdirs
     *
     * \details
     *   A directory entry is added connecting the parent inode to the child inode.
     *
     *  The following must be considered:
     *  - the first hole must be used;
     *  - the \c lnkcnt field of the child inode is not to be changed by this function.
     *
     *  \difficulty 6 (high)
     *
     * \pre \c pih is a valid inode handler of a directory where the user has write access
     * \pre \c name is a valid <em>base name</em> (it doesn't contain '/')
     * \pre \c cin is a valid inode number
     *
     * \throws EEXIST if \c name already exists
     *
     * \param [in] pih inode handler of the parent inode
     * \param [in] name the name of the entry to be created
     * \param [in] cin inode number of the entry to be created
     * 
     * \note
     *   When calling a function of any layer, the version with prefix \b so should be used,
     *   not the one with prefix \b grp or \b bin.
     */
    void soAddDirentry(int pih, const char *name, uint16_t cin);

    /* ************************************************** */

    /**
     * \anchor soDeleteDirentry
     *
     * \brief Delete an entry from a parent directory.
     * \ingroup mdirs
     *
     * \details
     *  The directory entries associated from the given name are cleaned (become empty).
     *
     *  The following must be considered:
     *  - to clean an entry its \c name field must be totally filled with the null
     *    character ('\0') (\c memset can be used)
     *    and \c in field with \ref UndefInodeReference
     *  - the \c lnkcnt field of the child inode is not to be changed by this function.
     *
     *  \difficulty 5 (medium-high)
     *
     * \pre \c pih is a valid inode handler of a directory where the user has write access
     * \pre \c name is a valid <em>base name</em> (it doesn't contain '/')
     *
     * \throws ENOENT if \c name does not exist
     *
     * \param [in] pih inode handler of the parent inode
     * \param [in] name name of the entry
     *
     * \return the inode number associated to the deleted entry
     *
     * \note The \c lnkcnt of the child inode is not to be changed by this function.
     * \note
     *   When calling a function of any layer, the version with prefix \b so should be used,
     *   not the one with prefix \b grp or \b bin.
     */
    uint16_t soDeleteDirentry(int pih, const char *name);

    /* ************************************************** */

    /**
     * \anchor soRenameDirentry
     *
     * \brief Rename an entry of a directory.
     * \ingroup mdirs
     *
     * \details
     *   A directory entry associated from the given directory is renamed.
     *
     *  The following must be considered:
     *  - The renaming can not be done deleting the entry and adding a new one.
     *
     *  \difficulty 3 (very-high)
     *
     * \pre \c pih is a valid inode handler of a directory where the user has write access
     * \pre \c name and \c newName are valid <em>base names</em> (they don't contain '/')
     *
     * \throws ENOENT if \c name does not exist
     * \throws EEXIST if \c newName already exists
     * 
     * \param [in] pih inode handler of the parent inode
     * \param [in] name current name of the entry
     * \param [in] newName new name for the entry
     *
     * \note
     *   When calling a function of any layer, the version with prefix \b so should be used,
     *   not the one with prefix \b grp or \b bin.
     */
    void soRenameDirentry(int pih, const char *name, const char *newName);

    /* ************************************************** */

    /**
     * \anchor soCheckDirectoryEmptiness
     *
     * \brief Check directory emptiness
     * \ingroup mdirs
     *
     * \details
     *   The directory is traversed to verified if the only existing entries are "." and "..".
     *
     *  The following must be considered:
     *  - there can exist empty entries between ocuppied entries.
     *
     *  \difficulty 3 (medium-low)
     *
     * \pre \c pih is a valid inode handler of a directory where the user has read access
     *
     * \param [in] ih handler of the inode to be checked
     * 
     * \note
     *   When calling a function of any layer, the version with prefix \b so should be used,
     *   not the one with prefix \b grp or \b bin.
     */
    bool soCheckDirectoryEmptiness(int ih);

    /* ************************************************** */
    /** @} close group mdirs */
    /* ************************************************** */

};

