/**
 * \file
 * \brief Functions to manage the state of data clusters
 * \details
 *   Data clusters may be in one of the states:
 *   - in-use -- part of a file or containing cluster references 
 *   - free-in-head-cache -- free with its reference in the head cache
 *   - free-in-tail-cache -- free with its reference in the tail cache
 *   - free-in-cluster -- free with its reference in a cluster
 *
 *   The functions available in this module implement transitions betweem these states.
 * 
 *  \author Artur Pereira 2008-2009, 2016-2020
 *  \author Miguel Oliveira e Silva 2009, 2017
 *  \author António Rui Borges - 2010-2015
 *
 */
#pragma once

#include <stdint.h>

namespace sofs26
{

    /**
     * \defgroup mclusters mclusters
     * \brief \c sofs26 Manage the state of data clusters
     * @{ 
     */

    /* *************************************************** */

    /**
     * \anchor soAllocCluster
     * \brief Allocate a free cluster.
     * \ingroup mclusters
     *
     * \details 
     * A reference to a free cluster is retrieved from the head cache.
     *
     *  The following must be considered:
     *  - if the head cache is empty, the proper replenish function 
     *    (\ref soReplenishFromCluster or \ref soReplenishFromSuperblock) must be called first;
     *  - the first reference must be retrieved from the head cache and returned
     *
     * \throw ENOSPC if there are no free clusters
     *
     * \return the number (reference) of the cluster allocated
     *
     * \difficulty 3 (medium-low)
     *
     */
    uint32_t soAllocCluster();

    /* *************************************************** */

    /**
     * \anchor soFreeCluster
     * \brief Free the cluster referenced.
     * \ingroup mclusters
     *
     * details
     *   The reference of the freed cluster is inserted into the tail cache:
     *
     *  The following must be considered:
     *  - if the tail cache is full, the deplete function (\ref soDeplete) must be called first
     *  - The reference must be inserted at the first empty cell
     *  - some superblock's fields must be updated properly.
     *
     * \throw EINVAL if cluster number is not valid.
     *
     * \param [in] cn the number (reference) of the cluster to be freed
     *
     * \difficulty 2 (low)
     *
     * \note
     * When calling a function of any layer, the version with prefix \b so should be used,
     *   not the one with prefix \b grp or \b bin.
     */
    void soFreeCluster(uint32_t cn);

    /* *************************************************** */

    /**
     * \anchor soReplenishFromSuperblock
     * \brief Replenish the head cache from the tail cache
     * \ingroup mclusters
     *
     * \details 
     *   References to free clusters should be transferred from the 
     *   the tail cache to the head cache:
     *
     *   The following must be considered:
     *   - do nothing if the head cache is not empty
     *   - after transferring a reference from A to B,
     *     the value in A must become \ref UndefClusterReference
     *   - the superblock must be properly updated.
     *
     *  \difficulty 3 (medium-low)
     *
     */
    void soReplenishFromSuperblock();

    /* *************************************************** */

    /**
     * \anchor soReplenishFromCluster
     * \brief Replenish the head cache from the first free reference clusters
     * \ingroup mclusters
     *
     * \details 
     *   References to free clusters should be transferred from the 
     *   first cluster of references to free clusters to the head cache:
     *
     *   The following must be considered:
     *   - do nothing if the head cache is not empty
     *   - after transferring a reference from A to B,
     *     the value in A must become \ref UndefClusterReference
     *   - if the first reference cluster becomes empty,
     *     the second must become the first;
     *   - if the first reference cluster is also the last,
     *     this situation must be registered in the superblock
     *
     *  \difficulty 5 (medium-high)
     *
     */
    void soReplenishFromCluster();

    /* *************************************************** */

    /**
     * \anchor soDeplete
     * \brief Deplete the tail cache
     * \ingroup mclusters
     *
     * \details
     *   References to free clusters should be transferred from the tail cache
     *   to the last cluster of references to free clusters.
     *
     *   The following must be considered:
     *   - do nothing if the tail cache is not full;
     *   - if no reference cluster exist,
     *     one should be allocated and used;
     *   - similar if the last reference cluster becomes full;
     *   - after transferring a reference from A to B, the value in A becomes UndefClusterReference
     * .
     *
     *  \difficulty 5 (medium-high)
     *
     *
     */
    void soDeplete();

    /* ***************************************** */

    /**
     * \anchor soReadCluster
     * \brief Read a cluster of the cluster zone
     * \details
     *   ...
     * \ingroup mclusters
     *
     * \param[in] cn number of cluster to be read
     * \param[in] buf pointer to the buffer where the data must be read into
     */
    void soReadCluster(uint32_t cn, void *buf);

    /* ***************************************** */

    /**
     * \anchor soWriteCluster
     * \brief Write a cluster of the cluster zone
     * \details
     *   ...
     * \ingroup mclusters
     *
     * \param[in] cn number of cluster to be read
     * \param[in] buf pointer to the buffer where the data must be written from
     */
    void soWriteCluster(uint32_t cn, void *buf);

    /* ***************************************** */

    /*
     * \anchor soGetClusterSize
     * \brief return the size in bytes of a cluster
     * \ingroup mclusters
     * \details
     *   The size in bytes of a block is constante (\c BlockSize).
     *   However, the size in blocks of a cluster depends on the formatting.
     *   Thus, the size in bytes of a cluster may change from disk to disk.
     *   This a convenient function to facilitate higher level functions to know that size.
     * \return The size in bytes of a cluster
     */
    uint32_t soGetClusterSize();

    /* *************************************************** */
    /** @} close group mclusters */
    /* *************************************************** */

};

