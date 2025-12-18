#ifndef LINEARLIST_H_INCLUDED
#define LINEARLIST_H_INCLUDED

#include<stdio.h>
#include<stdlib.h>
#include<string.h>

#define MAX_STATIONS 20
#define MAX_ROUTES 10
#define MAX_DEPTH 20

struct Station {
	int route;
	char station_name[20];
	int pre_dist;
};

extern struct Station map[MAX_ROUTES][MAX_STATIONS];
extern int route_num;
extern int visited_times;
extern int visited[MAX_ROUTES];

void clr();
int checkRtRep(int route);
int checkStaRep(int line, int num, char station[]);
int checkLine(int id);
int checkNum(int line);
void print1();
void print2();
void addRoute(int id);
void deleteRoute(int id);
void checkRoute();
void addSiteFront(int line, int num);
void addSiteEnd(int line, int num);
void addSiteMiddle(int line, int num);
void deleteSite(int line, int num);
void modifySite(int line, int num);
void findSite(int line, int num);
void printSite(int line, int st, int ed);
int checkStaRt(char station[], int* arr);
int checkVisited(int line);
void addVisited(int line);
int findDRoute(char st[], char ed[]);
int findTRoute(char st[], char ed[], int times, int pre);
void findRoute(char st[], char ed[]);
void operate();
void init();

#endif // LINEARLIST_H_INCLUDED
