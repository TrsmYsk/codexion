/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   codexion.h                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yterashi <yterashi@student.42tokyo.jp>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/02 21:08:54 by yusuke            #+#    #+#             */
/*   Updated: 2026/12/02 23:11:56 by yterashi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef CODEXION_H
# define CODEXION_H

# include <pthread.h>
# include <stdio.h>
# include <stdlib.h>
# include <unistd.h>
# include <sys/time.h>
# include <time.h>
# include <string.h>
# include <stdbool.h>

typedef enum    e_scheduler
{
    FIFO,
    EDF
}   t_scheduler;

typedef struct  s_config
{
    int         number_of_coders;
    long        time_to_burnout;
    long        time_to_compile;
    long        time_to_debug;
    long        time_to_refactor;
    int         number_of_compiles_required;
    long        dongle_cooldown;
    t_scheduler scheduler;
}   t_config;

typedef struct s_request
{
    int     coder_id;
    long    arrival_order;
    long    deadline;
}   t_request;

typedef struct s_heap
{
    t_request   *requests;
    int         size;
    int         capacity;
    t_scheduler scheduler;
}   t_heap;

typedef struct s_dongle
{
    int             id;
    int             owner;
    long            available_at;
    pthread_mutex_t mutex;
    t_heap          queue;
}   t_dongle;

typedef struct s_simulation t_simulation;

typedef struct s_coder
{
    int             id;
    pthread_t       thread;
    long            last_compile_start;
    int             compile_count;
    t_dongle        *left;
    t_dongle        *right;
    t_simulation    *sim;
}   t_coder;

struct  s_simulation
{
    t_config    config;
    t_coder     coders;
    t_dongle    *dongles;
    long        start_time;
    long        request_sequence;
    bool        stop;
    pthread_t   monitor_thread;
};

#endif