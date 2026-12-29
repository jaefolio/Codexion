/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   codexion.h                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jifoo <jifoo@student.42kl.edu.my>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/28 17:00:18 by jifoo             #+#    #+#             */
/*   Updated: 2026/12/29 15:21:09 by jifoo            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef CODEXION_H
# define CODEXION_H

# include <pthread.h>
# include <sys/time.h>
# include <time.h>
# include <unistd.h>
# include <stdlib.h>
# include <stdio.h>
# include <string.h>
# include <limits.h>
# include <stdint.h>

typedef struct s_request
{
	long	coder_id;
	long	deadline;
	long	ticket;
}	t_request;

typedef struct s_heap
{
	t_request	*data;
	long		size;
	long		capacity;
}	t_heap;

typedef struct s_params
{
	long	nb_coders;
	long	time_to_burnout;
	long	time_to_compile;
	long	time_to_debug;
	long	time_to_refactor;
	long	nb_compiles_required;
	long	dongle_cooldown;
	char	*scheduler;
}	t_params;

typedef struct s_coder
{
	long			id;
	long			n_compiles;
	long			last_compile_start;
	long			left_dongle_id;
	long			right_dongle_id;
	struct s_hub	*hub;
	pthread_t		thread;
	long			first_dongle;
	long			second_dongle;
	pthread_mutex_t	compile_mutex;
}	t_coder;

typedef struct s_dongle
{
	long			id;
	pthread_mutex_t	mutex;
	pthread_cond_t	cond;
	int				held;
	long			available_at;
	t_heap			queue;
}	t_dongle;

typedef struct s_hub
{
	t_params		params;
	t_coder			*coders;
	t_dongle		*dongles;
	long			n_mutex_initialised;
	long			start_time;
	pthread_mutex_t	log_mutex;
	int				log_mutex_initialised;
	int				stop_flag;
	pthread_mutex_t	state_mutex;
	int				state_mutex_initialised;
	int				started;
	pthread_cond_t	state_changed;
	int				state_changed_initialised;
	long			n_cond_initialised;
	long			n_compile_initialised;
	pthread_t		monitor;
	int				is_edf;
	long			next_ticket;
}	t_hub;

typedef struct timeval	t_timeval;
typedef struct timespec	t_timespec;

/* parsing: src/parsing/parser.c */
int				validate_input(t_params *params);
int				parse_input(t_hub *hub, t_params *params, char **args);

/* init: src/init/ */
int				init_hub(t_hub *hub, t_params *params);
int				init_coders(t_hub *hub, t_params *params);
int				init_dongles(t_hub *hub, t_params *params);
void			cleanup_hub(t_hub *hub, t_params *params);

/* simulation: src/simulation/ */
int				init_thread(t_hub *hub);
void			*coder_routine(void *arg);
void			*monitor_routine(void *arg);

/* dongles: src/dongles/ */
int				take_dongles(t_coder *coder);
void			release_dongle(t_hub *hub, t_dongle *dongle);
int				dongle_ready(t_dongle *dongle);
long			take_ticket(t_hub *hub);
t_request		make_request(t_coder *coder);
int				my_turn(t_coder *coder, t_dongle *first, t_dongle *second);

/* heap: src/heap/ */
int				heap_init(t_heap *h, long capacity);
void			heap_free(t_heap *h);
int				heap_push(t_heap *h, t_request r, int is_edf);
int				heap_pop(t_heap *h, int is_edf);
t_request		heap_peek(t_heap *h);
int				comes_before(t_request a, t_request b, int is_edf);
void			swap_req(t_request *a, t_request *b);
void			sift_up(t_heap *h, long i, int is_edf);
void			sift_down(t_heap *h, long i, int is_edf);

/* utils: src/utils/ */
long			now_ms(void);
void			deadline_in_ms(t_timespec *ts, long ms);
void			precise_sleep(t_hub *hub, long ms);
int				log_status(t_coder *coder, const char *msg);
void			log_compile(t_coder *coder);
int				should_stop(t_hub *hub);
void			request_stop(t_hub *hub);
void			wait_for_start(t_hub *hub);
int				raise_error(char *str);
long			ft_atol(char *str);

#endif
