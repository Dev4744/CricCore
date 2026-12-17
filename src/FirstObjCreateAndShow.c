#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#define ERR (1)

typedef struct LineT{
	unsigned int start_index;
	unsigned char length;
}LineT;
typedef struct ContentT{
	unsigned short nl; //line number of content line
	unsigned char start;
}ContentT;
typedef struct Players{ // will store the line number and starting index of a each teams 1st player.
	unsigned short *team_nl;
	unsigned char start_index;
}Players;
typedef struct delT{
	unsigned short start;
	ContentT striker, non_striker;
	unsigned char del_no;
	ContentT del_type, runs, wicket_name;
}DelT;
typedef struct overT{
	unsigned short start;
	DelT *ds;
	unsigned char over_no, ndel;
	ContentT bowler;
}OverT;
typedef struct InningT{
	OverT *overs;
	ContentT teamName;
	unsigned char novers;
	unsigned short start, end;
}InningT;
typedef struct Metadata{ //match summary
	ContentT *team;
	Players teamPlayer;
	InningT *inn;
}matchData;

//---------------------------------------------------------------------------------------------------
int main(int aa, char **ab)
{
	/*if (aa != 2) {
		fprintf(stderr, "Usage: %s <input file name>\n", ab[0]);
		return 2;
	}*/

	size_t size;
	FILE *f = fopen(ab[1], "rb"); // open file in the so called binary mode
	if (!f) return ERR; // error opening file

	if (fseek(f, 0, SEEK_END) != 0) {
		fclose(f); return ERR; 
	}
	size = ftell(f); //get the length of the input file
	if (size < 0) {
		fclose(f); return ERR;
	}
	if (fseek(f, 0, SEEK_SET) != 0) {
		fclose(f); return ERR;
	}

	char *buf = malloc(size); // try to allocate sufficient space
	if (!buf) {
		fclose(f); return ERR;
	}

	size_t read = fread(buf, 1, size, f); //try to read the entire file in one go
	if (read != size) {  //if could not read the complete file exit
		if (ferror(f)) {
			free(buf); fclose(f); return ERR;
		}
	}
	fclose(f);
	if (!buf) {
		perror("Failed to read file\n");
		return ERR;
	}
	unsigned long nl = 0, cnt = 0;
	while (cnt < size) {
		if(buf[cnt] == '\n') nl += 1;
		cnt += 1;
	}

	LineT *lines = malloc(nl * (sizeof(LineT))); // try to allocate sufficient space for the lines sequence

	printf("Total number of lines is: %ld\n", nl);
	if (!lines) {
		fclose(f); return ERR;
	}

	cnt = 0; // we shall use the cnt again for our computation
	unsigned long lnsize = 1, lncnt = 0; // why lnsize must be set to 1??
	lines[lncnt].start_index = 0;
	while (cnt < size-1) {
		if(buf[cnt] == '\n') {
			lines[lncnt].length = lnsize - 1;
			lncnt += 1;
			lines[lncnt].start_index = cnt + 1;
			lnsize = 0;
		}
		lnsize += 1, cnt += 1; 
	}
	lines[lncnt].length = lnsize-1;

	matchData match;
	match.inn = malloc(2 * sizeof(InningT));
	match.teamPlayer.team_nl = malloc(2 * sizeof(unsigned short));
	match.team = malloc(2 * sizeof(ContentT));
	unsigned long temp;
	unsigned char i,j, overcnt=0;
	char *plr_str = "  players:";
	char *inn1_str = "- 1st innings:";
	char *inn2_str = "- 2nd innings:";
	char *team_name_str = "  teams:";
	char *del_str = "    - ";
	char team_name_len = 8, plr_len = 10, del_str_len = 6, inn_str_len = 14; 
	unsigned long m;
	lncnt = 0;
	unsigned short k = 0;
	while(lncnt < nl){
		//To search for first player's line no
		temp = lines[lncnt].start_index;
		for(i=0; buf[temp+i] == plr_str[i]; i += 1);

		if(i == plr_len){		// if '  players:' found set team1, team2 players nl; find index at player names appear;
			match.teamPlayer.team_nl[0] = lncnt + 2;
			match.teamPlayer.team_nl[1] = match.teamPlayer.team_nl[0] + 12; // skip 11 players and 1 teamName line
			cnt = lines[lncnt+2].start_index;
			for(j=0; !(((buf[cnt+j] >= 'A') && (buf[cnt+j] <= 'Z')) || ((buf[cnt+j] >= 'a') && (buf[cnt+j] <= 'z'))); j += 1);
			match.teamPlayer.start_index = j;
		}
		// Check 1st inning started
		for(i=0; buf[temp+i] == inn1_str[i]; i += 1);
		if(i == inn_str_len) match.inn[0].start = lncnt + 3;

		// Check if 2nd inning started
		for(i=0; buf[temp+i] == inn2_str[i]; i += 1);
		if(i == inn_str_len){		//if yes end 1st inn and start 2nd inn
			match.inn[0].end = lncnt-1;
			match.inn[1].start = lncnt + 3;
			match.inn[1].end = nl-1;
			match.inn[0].novers = overcnt; // 1st inning Over Count
			k = 1;
			overcnt = 0;
		}
		// To count Overcnt
		for(i=0; buf[temp+i] == del_str[i]; i += 1);
		m = temp+i;
		if(i == del_str_len){
			if(buf[m] >='0' && buf[m] <= '9') m += 1;
			if(buf[m] >='0' && buf[m] <= '9') m += 1;
			if(buf[m] == '.') m += 1;
			if(buf[m] =='1') {

				overcnt += 1;
			}
		}
		//To find 'teams:' then init teamdata with team names
		for(i=0; buf[temp+i] == team_name_str[i]; i += 1);
		if(i == team_name_len){
			match.team[0].nl = lncnt + 1;
			match.team[1].nl = lncnt + 2;
			m = lines[match.team[0].nl].start_index;
			for(j=0; !((buf[m+j] >= 'A') && (buf[m+j] <= 'Z')); j += 1);
			match.team[0].start = j;
			match.team[1].start = j;
		}
		lncnt += 1;
	}
	match.inn[1].novers = overcnt;
	//To find del count in each over 
	match.inn[0].overs = malloc(match.inn[0].novers * sizeof(OverT));
	match.inn[1].overs = malloc(match.inn[1].novers * sizeof(OverT));
	char *bowler_str = "        bowler:";
	unsigned char bowler_str_len = 15;
	unsigned char over_no = 0, delcnt = 1,end;
	for(end=0; end<2; end += 1){ 		// Not Intended
		cnt = match.inn[end].end;
		match.inn[end].overs[0].start = match.inn[end].start;
		match.inn[end].overs[0].over_no = 1;
		over_no = 0, delcnt = 1;
		lncnt = match.inn[end].start + 1;
		while(lncnt <= cnt){
			temp = lines[lncnt].start_index;
			for(i=0; buf[temp+i] == del_str[i]; i += 1);
			m = temp+i;
			if(i == del_str_len){
				if(buf[m] >='0' && buf[m] <= '9') m += 1;
				if(buf[m] >='0' && buf[m] <= '9') m += 1;
				if(buf[m] == '.') m += 1;
				if(buf[m] =='1'){
					match.inn[end].overs[over_no].ndel = delcnt;
					over_no += 1;
					match.inn[end].overs[over_no].over_no = over_no + 1;
					match.inn[end].overs[over_no].start = lncnt;
					delcnt = 1;
				} else 
					delcnt += 1;
			}
			for(i=0; buf[temp+i] == bowler_str[i]; i += 1); // Find Bowler Name Line
			if(i == bowler_str_len){
				match.inn[end].overs[over_no].bowler.nl = lncnt;
				match.inn[end].overs[over_no].bowler.start = i+1;
			}
			lncnt += 1;
		}
		match.inn[end].overs[over_no].ndel = delcnt; // To set Last Over del count
	}

	// to allocate memory for each del according to ndel of each over
	// set all del wicket, del_type(extras) attribute to 0(Means No data; can't set to negative due to unsigned type)
	for(end=0; end<2; end += 1){
		for(i = 0; i < match.inn[end].novers; i += 1){
			match.inn[end].overs[i].ds = malloc(match.inn[end].overs[i].ndel * sizeof(DelT));
			for(j=0; j<match.inn[end].overs[i].ndel; j += 1){
				match.inn[end].overs[i].ds[j].wicket_name.nl = 0;
				match.inn[end].overs[i].ds[j].wicket_name.start = 0;
				match.inn[end].overs[i].ds[j].del_type.nl = 0;
				match.inn[end].overs[i].ds[j].del_type.start = 0;		
			}
		}
	}
	// To set del value indexes
	char *stkr_str = "        batsman:";
	char *non_stkr_str = "        non_striker:";
	char *run_str = "          total:";
	char *extras_str = "        extras:\n";
	char *wicket_str = "          player_out:";
	char stkr_str_len = 16, non_stkr_str_len = 20, run_str_len = 16, extras_str_len = 16, wicket_str_len = 21;

	for(end=0; end<2; end += 1){
		match.inn[end].overs[0].ds[0].del_no = 1;
		match.inn[end].overs[0].ds[0].start = match.inn[end].start;
		lncnt = match.inn[end].start + 1;
		over_no = 0, delcnt = 1;
		while(lncnt <= match.inn[end].end){
			temp = lines[lncnt].start_index;
			for(i=0; buf[temp+i] == del_str[i]; i += 1);
			m = temp+i;
			if(i == del_str_len){
				if(buf[m] >='0' && buf[m] <= '9') m += 1;
				if(buf[m] >='0' && buf[m] <= '9') m += 1;
				if(buf[m] == '.') m += 1;
				if(buf[m] =='1') {
					over_no += 1;
					delcnt = 1;
				}
				else {
					delcnt += 1;
				}
				match.inn[end].overs[over_no].ds[delcnt-1].del_no = delcnt;
				match.inn[end].overs[over_no].ds[delcnt-1].start = lncnt;
				match.inn[end].overs[over_no].ds[delcnt-1].wicket_name.nl = 0;
				match.inn[end].overs[over_no].ds[delcnt-1].wicket_name.start = 0;
			}
			// striker Name
			for(i=0; buf[temp+i] == stkr_str[i]; i += 1);
			if(i == stkr_str_len){
				match.inn[end].overs[over_no].ds[delcnt-1].striker.nl = lncnt;
				match.inn[end].overs[over_no].ds[delcnt-1].striker.start = i+1;
			}
			// Non Striker Name
			for(i=0; buf[temp+i] == non_stkr_str[i]; i += 1);
			if(i == non_stkr_str_len){
				match.inn[end].overs[over_no].ds[delcnt-1].non_striker.nl = lncnt;
				match.inn[end].overs[over_no].ds[delcnt-1].non_striker.start = i+1;
			}
			// runs of each del
			for(i=0; buf[temp+i] == run_str[i]; i += 1);
			if(i == run_str_len){
				match.inn[end].overs[over_no].ds[delcnt-1].runs.nl = lncnt;
				match.inn[end].overs[over_no].ds[delcnt-1].runs.start = i+1;
			}
			// extras
			for(i=0; buf[temp+i] == extras_str[i]; i += 1);
			if(i == extras_str_len){
				match.inn[end].overs[over_no].ds[delcnt-1].del_type.nl = lncnt+1;
				m = lines[lncnt+1].start_index;
				for(j=0; !((buf[m+j] >= 'a') && (buf[m+j] <= 'z')); j += 1);
				match.inn[end].overs[over_no].ds[delcnt-1].del_type.start = j;
			}
			// wicket Batsman Name
			for(i=0; buf[temp+i] == wicket_str[i]; i += 1);
			if(i == wicket_str_len){
				match.inn[end].overs[over_no].ds[delcnt-1].wicket_name.nl = lncnt;
				match.inn[end].overs[over_no].ds[delcnt-1].wicket_name.start = i+1;
			}
			lncnt += 1;
		}
	}
	printf("\n----------------|--|-------------\n");
	printf("\ninn1.novers: %d, inn2.novers: %d", match.inn[0].novers, match.inn[1].novers);
	// Printing Team Names
	printf("\n----------------|--|-------------\n");
	printf("\nteam1 Name: ");
	fwrite((buf+lines[match.team[0].nl].start_index + match.team[0].start), 1, lines[match.team[0].nl].length - match.team[0].start,stdout);
	printf("\nteam2 Name: ");
	fwrite((buf+lines[match.team[1].nl].start_index + match.team[1].start), 1, lines[match.team[1].nl].length - match.team[1].start,stdout);

	// Printing team Player Names
	printf("\n----------------|--|-------------\n");
	for(cnt = 0; cnt<2; cnt += 1){
		printf("\nTeam %ld Players: \n", cnt+1);
		for(int k=0; k<11; k += 1){
			fwrite((buf+lines[match.teamPlayer.team_nl[cnt] + k].start_index + match.teamPlayer.start_index), 1,lines[match.teamPlayer.team_nl[cnt] + k].length - match.teamPlayer.start_index,stdout);
			printf("\n");
		}
	}
	printf("\n----------------|--|-------------\n");
	for(cnt=0; cnt<2; cnt += 1){
		printf("\nInning %ld: 2 Overs:", cnt+1);
		for(i=0; i<2; i += 1){
			for(j=0; j < match.inn[cnt].overs[i].ndel; j += 1){
				printf("\n\t%d.%d, Line Start: %d", match.inn[cnt].overs[i].over_no-1, match.inn[cnt].overs[i].ds[j].del_no, match.inn[cnt].overs[i].ds[j].start);
				printf("\n\t\tBatsman Name: ");
				m = lines[match.inn[cnt].overs[i].ds[j].striker.nl].start_index + match.inn[cnt].overs[i].ds[j].striker.start;
				while(buf[m] != '\n'){
					printf("%c", buf[m]);
					m += 1;
				}
				
				printf("\n\t\tNon Striker Name: ");
				m = lines[match.inn[cnt].overs[i].ds[j].non_striker.nl].start_index + match.inn[cnt].overs[i].ds[j].non_striker.start;
				while(buf[m] != '\n'){
					printf("%c", buf[m]);
					m += 1;
				}
				printf("\n\t\tBowler Name: ");
				m = lines[match.inn[cnt].overs[i].bowler.nl].start_index + match.inn[cnt].overs[i].bowler.start;
				while(buf[m] != '\n'){
					printf("%c", buf[m]);
					m += 1;
				}
				printf("\n\t\tRuns: %c", buf[lines[match.inn[cnt].overs[i].ds[j].runs.nl].start_index + match.inn[cnt].overs[i].ds[j].runs.start]);
				if(match.inn[cnt].overs[i].ds[j].del_type.nl != 0){
					printf("\n\t\tExtras: ");
					m = lines[match.inn[cnt].overs[i].ds[j].del_type.nl].start_index + match.inn[cnt].overs[i].ds[j].del_type.start;
					while(buf[m] != '\n'){
						printf("%c", buf[m]);
						m += 1;
					}
				}
				if(match.inn[cnt].overs[i].ds[j].wicket_name.nl != 0){
					printf("\n\t\tWicket Name: ");
					m = lines[match.inn[cnt].overs[i].ds[j].wicket_name.nl].start_index + match.inn[cnt].overs[i].ds[j].wicket_name.start;
					while(buf[m] != '\n'){
						printf("%c", buf[m]);
						m += 1;
					}
				}
			}
			printf("\n");
		}
	}

	return 0;
}
