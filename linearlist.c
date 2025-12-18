#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include"linearlist.h"

#define MAX_STATIONS 20
#define MAX_ROUTES 10
#define MAX_DEPTH 20

struct Station map[MAX_ROUTES][MAX_STATIONS];
int route_num = 2;
int visited_times = 0;
int visited[MAX_ROUTES];

void clr() {
	system("cls");
}
int checkRtRep(int route) {
	for (int i = 0; i < MAX_ROUTES; i++) {
		if (map[i][0].route == route)
			return i;
	}
	return -1;
}
int checkStaRep(int line, int num, char station[]) {
	for (int i = 0; i < num; i++) {
		if (strcmp(map[line][i].station_name, station) == 0)
			return i;
	}
	return -1;
}
int checkLine(int id) {
	int i;
	for (i = 0; i < MAX_ROUTES; i++) {
		if (map[i][0].route == id) {
			clr();
			return i;
		}
	}
	clr();
	getchar();
	printf("未找到线路\n");
	getchar();
	clr();
	return -1;
}
int checkNum(int line) {
	int i = 0;
	while ((strcmp(map[line][i].station_name, "END") != 0) && i < MAX_STATIONS)
		i++;
	return i;
}
void print1() {
	printf("1:添加线路\n");
	printf("2:删除线路\n");
	printf("3:操作线路站点\n");
	printf("4:查看线路信息\n");
	printf("5:查询出行线路\n");
	printf("0:退出\n");
	printf("请输入操作数字:\n");
}
void print2() {
	printf("1:添加终点站1\n");
	printf("2:添加终点站2\n");
	printf("3:添加站点\n");
	printf("4:删除站点\n");
	printf("5:修改站点信息\n");
	printf("6:查找站点信息\n");
	printf("7:查看所有站点\n");
	printf("0:返回\n");
	printf("请输入操作数字:\n");
}
void addRoute(int id) {
	int i, j, flag = 1;
	if (checkRtRep(id) == -1) {
		for (i = 0; i < MAX_ROUTES; i++) {
			if (map[i][0].route == 0) {
				for (j = 0; j < MAX_STATIONS; j++)
					map[i][j].route = id;
				strcpy(map[i][0].station_name, "END");
				flag = 0;
				route_num++;
				break;
			}
		}
		clr();
		if (flag) {
			getchar();
			printf("线路数量达上限\n");
			getchar();
			clr();
		}
	} else {
		clr();
		getchar();
		printf("线路号重复\n");
		getchar();
		clr();
	}
}
void deleteRoute(int id) {
	int i, j, flag = 1;
	for (i = 0; i < MAX_ROUTES; i++) {
		if (id == map[i][0].route) {
			for (j = 0; j < MAX_STATIONS; j++)
				map[i][j].route = 0;
			flag = 0;
			route_num--;
			break;
		}
	}
	clr();
	if (flag) {
		getchar();
		printf("删除失败\n");
		getchar();
	}
}
void checkRoute() {
	int i;
	for (i = 0; i < MAX_ROUTES; i++) {
		if (map[i][0].route != 0)
			printf("%d ", map[i][0].route);
	}
	printf("\n");
	printf("共%d路\n", route_num);
	getchar();
	getchar();
	clr();
}
void addSiteFront(int line, int num) {
	if (num < MAX_STATIONS - 1) {
		int i, dist;
		char new_station[20];
		getchar();
		printf("请输入站点名:\n");
		fgets(new_station, sizeof(new_station), stdin);
		new_station[strcspn(new_station, "\n")] = '\0';
		if (checkStaRep(line, num, new_station) == -1) {
			printf("请输入与下一站距离:\n");
			scanf("%d", &dist);
			strcpy(map[line][num + 1].station_name, "END");
			for (i = num; i > 0; i--) {
				strcpy(map[line][i].station_name, map[line][i - 1].station_name);
				map[line][i].pre_dist = map[line][i - 1].pre_dist;
			}
			strcpy(map[line][0].station_name, new_station);
			map[line][0].pre_dist = 0;
			map[line][0].pre_dist = dist;
			clr();
		} else {
			clr();
			printf("站点重复\n");
			getchar();
			clr();
		}
	} else {
		getchar();
		printf("站点数量达上限\n");
		getchar();
		clr();
	}
}
void addSiteEnd(int line, int num) {
	if (num < MAX_STATIONS - 1) {
		int dist;
		char new_station[20];
		getchar();
		printf("请输入站点名:\n");
		fgets(new_station, sizeof(new_station), stdin);
		new_station[strcspn(new_station, "\n")] = '\0';
		if (checkStaRep(line, num, new_station) == -1) {
			printf("请输入与下一站距离:\n");
			scanf("%d", &dist);
			strcpy(map[line][num + 1].station_name, "END");
			strcpy(map[line][num].station_name, new_station);
			map[line][num].pre_dist = dist;
			clr();
		} else {
			clr();
			printf("站点重复\n");
			getchar();
			clr();
		}
	} else {
		getchar();
		printf("站点数量达上限\n");
		getchar();
		clr();
	}
}
void addSiteMiddle(int line, int num) {
	if (num < MAX_STATIONS - 1) {
		int dist;
		char pre_station[20], new_station[20], next_station[20];
		getchar();
		printf("请输入新站点相邻的站点名:\n");
		fgets(pre_station, sizeof(pre_station), stdin);
		pre_station[strcspn(pre_station, "\n")] = '\0';
		printf("请输入新站点另一个相邻的站点名:\n");
		fgets(next_station, sizeof(next_station), stdin);
		next_station[strcspn(next_station, "\n")] = '\0';
		printf("请输入站点名:\n");
		fgets(new_station, sizeof(new_station), stdin);
		new_station[strcspn(new_station, "\n")] = '\0';
		if (checkStaRep(line, num, new_station) == -1) {
			printf("请输入与下一站距离:\n");
			scanf("%d", &dist);
			for (int i = 0; i < num; i++) {
				if (strcmp(map[line][i].station_name, pre_station) == 0 && strcmp(map[line][i + 1].station_name, next_station) == 0) {
					for (int j = num; j > i + 1; j--) {
						strcpy(map[line][j].station_name, map[line][j - 1].station_name);
						map[line][j].pre_dist = map[line][j - 1].pre_dist;
					}
					strcpy(map[line][i + 1].station_name, new_station);
					map[line][i + 1].pre_dist = dist;
					clr();
					return;
				} else if (strcmp(map[line][i].station_name, next_station) == 0 && strcmp(map[line][i + 1].station_name, pre_station) == 0) {
					for (int j = num; j > i + 1; j--) {
						strcpy(map[line][j].station_name, map[line][j - 1].station_name);
						map[line][j].pre_dist = map[line][j - 1].pre_dist;
					}
					strcpy(map[line][i + 1].station_name, new_station);
					map[line][i + 1].pre_dist = dist;
					clr();
					return;
				}
			}
			clr();
			getchar();
			printf("添加失败\n");
			getchar();
			clr();
		} else {
			clr();
			printf("站点重复\n");
			getchar();
			clr();
		}
	} else {
		getchar();
		printf("站点数量达上限\n");
		getchar();
		clr();
	}
}
void deleteSite(int line, int num) {
	char station[20];
	getchar();
	printf("请输入站点名:\n");
	fgets(station, sizeof(station), stdin);
	station[strcspn(station, "\n")] = '\0';
	for (int i = 0; i < num; i++) {
		if (strcmp(map[line][i].station_name, station) == 0) {
			for (int j = i; j < num; j++) {
				strcpy(map[line][j].station_name, map[line][j + 1].station_name);
				map[line][j].pre_dist = map[line][j + 1].pre_dist;
			}
			clr();
			return;
		}
	}
	clr();
	getchar();
	printf("删除失败\n");
	getchar();
	clr();
}
void modifySite(int line, int num) {
	int dist;
	char station[20], new_station[20];
	getchar();
	printf("请输入要修改的站点名:\n");
	fgets(station, sizeof(station), stdin);
	station[strcspn(station, "\n")] = '\0';
	printf("请输入修改后的站点名:\n");
	fgets(new_station, sizeof(new_station), stdin);
	new_station[strcspn(new_station, "\n")] = '\0';
	printf("请输入修改后的与下一站距离:\n");
	scanf("%d", &dist);
	for (int i = 0; i < num; i++) {
		if (strcmp(map[line][i].station_name, station) == 0) {
			strcpy(map[line][i].station_name, new_station);
			map[line][i].pre_dist = dist;
			clr();
			return;
		}
	}
	clr();
	getchar();
	printf("修改失败\n");
	getchar();
	clr();
}
void findSite(int line, int num) {
	char station[20];
	getchar();
	printf("请输入站点名:\n");
	fgets(station, sizeof(station), stdin);
	station[strcspn(station, "\n")] = '\0';
	for (int i = 0; i < num; i++) {
		if (strcmp(map[line][i].station_name, station) == 0) {
			clr();
			printf("站点名: %s\n", map[line][i].station_name);
			printf("与上站距离: %d\n", map[line][i].pre_dist);
			getchar();
			clr();
			return;
		}
	}
	clr();
	getchar();
	printf("查找失败\n");
	getchar();
	clr();
}
void printSite(int line, int st, int ed) {
	printf("%d: ", map[line][0].route);
	if (st < ed) {
		for (int i = st; i <= ed; i++)
			printf("%s  ", map[line][i].station_name);
	} else {
		for (int i = st; i >= ed; i--)
			printf("%s  ", map[line][i].station_name);
	}
	printf("\n");
}
int checkStaRt(char station[], int* arr) {
	int i, j, cnt = 0;
	for (i = 0; i < MAX_ROUTES; i++) {
		if (checkRtRep(i) != -1) {
			for (j = 0; j < checkNum(i); j++) {
				if (strcmp(map[i][j].station_name, station) == 0) {
					arr[cnt] = i;
					cnt++;
					break;
				}
			}
		}
	}
	return cnt;
}
int checkVisited(int line) {
	int i;
	for (i = 0; i < visited_times; i++)
		if (visited[i] == line)
			return 1;
	return 0;
}
void addVisited(int line) {
	int i;
	for (i = 0; i < visited_times; i++)
		if (visited[i] == line)
			return;
	visited[visited_times] = line;
	visited_times++;
}
int findDRoute(char st[], char ed[]) {
	if (strcmp(st, ed) == 0) {
		printf("%s\n", st);
		return 0;
	}
	int i, j, cnt1, cnt2, pos1, pos2;
	int rts1[MAX_ROUTES], rts2[MAX_ROUTES];
	if (checkStaRt(st, rts1) == 0 || checkStaRt(ed, rts2) == 0)
		return 0;
	cnt1 = checkStaRt(st, rts1);
	cnt2 = checkStaRt(ed, rts2);
	for (i = 0; i < cnt1; i++) {
		for (j = 0; j < cnt2; j++) {
			if (rts1[i] == rts2[j]) {
				pos1 = checkStaRep(rts1[i], checkNum(rts1[i]), st);
				pos2 = checkStaRep(rts1[i], checkNum(rts1[i]), ed);
				printSite(rts1[i], pos1, pos2);
				return 1;
			}
		}
	}
	return 0;
}
int findTRoute(char st[], char ed[], int times, int pre) {
	int check[MAX_ROUTES];
	if (checkStaRt(st, check) == 0 || checkStaRt(ed, check) == 0)
		return 0;
	if (times >= MAX_DEPTH)
		return 0;
	if (findDRoute(st, ed))
		return 1;
	int i, j, k, cnt, pos1, pos2;
	int rts[MAX_ROUTES];
	cnt = checkStaRt(st, rts);
	for (i = 0; i < cnt; i++)
		if (checkVisited(rts[i]) || rts[i] == pre)
			rts[i] = -1;
	for (i = 0; i < cnt; i++) {
		if (rts[i] != -1) {
			for (j = 0; j < checkNum(rts[i]); j++) {
				for (k = 0; k < MAX_ROUTES; k++) {
					if (map[k][0].route != 0 && checkVisited(k) == 0 && k != rts[i] && k != pre) {
						if (checkStaRep(k, checkNum(k), map[rts[i]][j].station_name) != -1) {
							if (findTRoute(map[k][checkStaRep(k, checkNum(k), map[rts[i]][j].station_name)].station_name, ed, times + 1, rts[i])) {
								pos1 = checkStaRep(rts[i], checkNum(rts[i]), st);
								pos2 = checkStaRep(rts[i], checkNum(rts[i]), map[k][checkStaRep(k, checkNum(k), map[rts[i]][j].station_name)].station_name);
								printSite(rts[i], pos1, pos2);
								return 1;
							}
						}
					}
				}
			}
		}
		addVisited(rts[i]);
	}
	return 0;
}
void findRoute(char st[], char ed[]) {
	clr();
	if (findDRoute(st, ed)) {
		getchar();
		clr();
		return;
	}
	visited_times = 0;
	for (int i = 0; i < MAX_ROUTES; i++)
		visited[i] = -1;
	if (findTRoute(st, ed, 0, -1)) {
		getchar();
		clr();
		return;
	}
	printf("查询失败\n");
	getchar();
	clr();
	return;
}
void operate() {
	int op1, op2, line, num, id;
	char st[20], ed[20];
	print1();
	while (scanf("%d", &op1) != EOF && op1 != 0) {
		clr();
		switch (op1) {
			case 1:
				printf("请输入线路号:\n");
				scanf("%d", &id);
				addRoute(id);
				break;
			case 2:
				printf("请输入线路号:\n");
				scanf("%d", &id);
				deleteRoute(id);
				break;
			case 3:
				printf("请输入要操作的线路:\n");
				scanf("%d", &id);
				line = checkLine(id);
				if (line != -1) {
					print2();
					while (scanf("%d", &op2) != EOF && op2 != 0) {
						clr();
						num = checkNum(line);
						switch (op2) {
							case 1:
								addSiteFront(line, num);
								break;
							case 2:
								addSiteEnd(line, num);
								break;
							case 3:
								addSiteMiddle(line, num);
								break;
							case 4:
								deleteSite(line, num);
								break;
							case 5:
								modifySite(line, num);
								break;
							case 6:
								findSite(line, num);
								break;
							case 7:
								printSite(line, 0, num - 1);
								getchar();
								getchar();
								clr();
								break;
						}
						print2();
					}
				}
				clr();
				break;
			case 4:
				checkRoute();
				break;
			case 5:
				getchar();
				printf("请输入起点站点名:\n");
				fgets(st, sizeof(st), stdin);
				st[strcspn(st, "\n")] = '\0';
				printf("请输入终点站点名:\n");
				fgets(ed, sizeof(ed), stdin);
				ed[strcspn(ed, "\n")] = '\0';
				findRoute(st, ed);
				break;
		}
		print1();
	}
	clr();
	return;
}
void init() {
	route_num = 5;
	int i, j;
	for (i = 0; i < MAX_ROUTES; i++)
		for (j = 0; j < MAX_STATIONS; j++)
			map[i][j].route = 0;
	/*map[0][0] = (struct Station) {
		1, "A", 0
	};
	map[0][1] = (struct Station) {
		1, "B", 10
	};
	map[0][2] = (struct Station) {
		1, "C", 15
	};
	map[0][3] = (struct Station) {
		1, "D", 8
	};
	map[0][4] = (struct Station) {
		1, "E", 20
	};
	map[0][5] = (struct Station) {
		1, "END", 0
	};

	map[1][0] = (struct Station) {
		2, "O", 0
	};
	map[1][1] = (struct Station) {
		2, "P", 12
	};
	map[1][2] = (struct Station) {
		2, "C", 18
	};
	map[1][3] = (struct Station) {
		2, "Q", 9
	};
	map[1][4] = (struct Station) {
		2, "R", 14
	};
	map[1][5] = (struct Station) {
		2, "END", 0
	};*/



	map[0][0] = (struct Station) {
		1, "A", 5
	};
	map[0][1] = (struct Station) {
		1, "B", 8
	};
	map[0][2] = (struct Station) {
		1, "C", 12
	};
	map[0][3] = (struct Station) {
		1, "D", 15
	};
	map[0][4] = (struct Station) {
		1, "END", 0
	};

	map[1][0] = (struct Station) {
		2, "E", 6
	};
	map[1][1] = (struct Station) {
		2, "F", 10
	};
	map[1][2] = (struct Station) {
		2, "G", 14
	};
	map[1][3] = (struct Station) {
		2, "H", 18
	};
	map[1][4] = (struct Station) {
		2, "END", 0
	};

	map[2][0] = (struct Station) {
		3, "L", 5
	};
	map[2][1] = (struct Station) {
		3, "C", 9
	};
	map[2][2] = (struct Station) {
		3, "M", 13
	};
	map[2][3] = (struct Station) {
		3, "N", 16
	};
	map[2][4] = (struct Station) {
		3, "G", 20
	};
	map[2][5] = (struct Station) {
		3, "O", 24
	};
	map[2][5] = (struct Station) {
		3, "END", 0
	};

	map[3][0] = (struct Station) {
		4, "I", 4
	};
	map[3][1] = (struct Station) {
		4, "E", 8
	};
	map[3][2] = (struct Station) {
		4, "J", 12
	};
	map[3][3] = (struct Station) {
		4, "K", 16
	};
	map[3][4] = (struct Station) {
		4, "END", 0
	};

	map[4][0] = (struct Station) {
		5, "P", 0
	};
	map[4][1] = (struct Station) {
		5, "Q", 0
	};
	map[4][2] = (struct Station) {
		5, "G", 0
	};
	map[4][3] = (struct Station) {
		5, "R", 0
	};
	map[4][4] = (struct Station) {
		5, "J", 0
	};
	map[4][5] = (struct Station) {
		5, "END", 0
	};
}
