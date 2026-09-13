*This project has been created as part of the 42 curriculum by rlaghsal.*

# Philosophers

## Description

Simulation du problème des philosophes à table. Chaque philosophe est un thread
qui alterne entre manger, dormir et penser. Il y a autant de fourchettes que de
philosophes et il en faut deux pour manger, ce qui crée un risque d'interblocage.
Chaque fourchette est protégée par un mutex, et un moniteur surveille les
philosophes pour détecter une mort par famine.

## Instructions

```
make
./philo number_of_philosophers time_to_die time_to_eat time_to_sleep [number_of_times_each_philosopher_must_eat]
```

Les temps sont en millisecondes. Exemple :

```
./philo 5 800 200 200
```

## Resources

- man pthread_create, pthread_mutex_init, gettimeofday, usleep
- Problème du dîner des philosophes (Dijkstra, 1965) :
  https://en.wikipedia.org/wiki/Dining_philosophers_problem

Usage de l'IA : j'ai écrit le projet moi-même et utilisé Claude pour me
débloquer — explications sur les threads, les mutex et l'interblocage, relecture
et correction de mes fonctions, et tests (norminette, valgrind, helgrind).
J'ai aussi utilisé l'IA juste pour la création de mes fichiers, car j'avais réfléchi à la structure de mon projet et donc je savais les fichiers dont j'aurai besoin.
