#include <stdio.h>
#include <stdlib.h>

#define ERR (1)

/*
 * Here we shall construct the lines object as discussed in the class.
 * Exercise: try constructing some other objects in a similar manner.
 5* */
typedef struct LineT{
        unsigned int start_index;
        unsigned char length;
}LineT;

typedef struct ContentT{
        unsigned short nl; //line number of content line
        unsigned char start;
}ContentT;

typedef struct Players{ // will store the line number and starting index of a each teams 1st player.
        unsigned short team1_nl, team2_nl;
        unsigned char start_index;
}Players;

typedef struct Metadata{ //match summary
        ContentT team1;
        ContentT team2;
}Metadata;

typedef struct delT{
        unsigned short start;
        ContentT striker; // p1.t1_players.start
        ContentT non_striker; // p1.t1_players.start
        unsigned char del_no;
        ContentT del_type;
        ContentT runs;
        ContentT wicket_name;
}DelT;

typedef struct overT{
        unsigned short start;
        DelT *ds;
        unsigned char over_no, ndel;
	ContentT bowler;
}OverT;

typedef struct InningT{
        OverT *overs;
        unsigned char novers;
        unsigned short start, end;
}InningT;

typedef struct Match_Innings{
        InningT inn1;
        InningT inn2;
}Match_Innings;

//---------------------------------------------------------------------------------------------------
int main(int aa, char **ab)
{
    if (aa != 2)
    {
        fprintf(stderr, "Usage: %s <input file name>\n", ab[0]);
        return 2;
    }

    size_t size;
    FILE *f = fopen(ab[1], "rb"); // open file in the so called binary mode
    if (!f) return ERR; // error opening file

    if (fseek(f, 0, SEEK_END) != 0)
    {
      fclose(f); return ERR; 
    }
    size = ftell(f); //get the length of the input file
    if (size < 0)
    {
      fclose(f); return ERR;
    }
    if (fseek(f, 0, SEEK_SET) != 0)
    {
      fclose(f); return ERR;
    }

    char *buf = malloc(size); // try to allocate sufficient space
    if (!buf) //if allocation fails exit
    {
      fclose(f); return ERR;
    }

    size_t read = fread(buf, 1, size, f); //try to read the entire file in one go
    if (read != size)
    {
        //if could not read the complete file exit
        if (ferror(f))
        {
          free(buf); fclose(f); return ERR;
        }
    }
    fclose(f);
    if (!buf)
    {
        perror("Failed to read file");
        return ERR;
    }

    // Here we shall construct the lines object as discussed in the class.
    // first we shall find the number of lines present in the input
    // file.

    unsigned long nl = 0, cnt = 0;
    while (cnt <= size)
    {
      if(buf[cnt] == '\n') nl++;
      ++cnt;
    }

    printf("\n---------Begin-------\n");
    printf("Total number of lines is: %ld\n", nl);
    LineT *lines = malloc(nl * (sizeof(LineT))); // try to allocate sufficient space for the lines sequence

    if (!lines) //if allocation fails exit
    {
      fclose(f); return ERR;
    }

    // Now that we have got sufficient memory allocated,
    // we shall continue the construction of the lines object
    // as discussed in the class.

    cnt = 0; // we shall use the cnt again for our computation
    unsigned long lnsize = 1, lncnt = 0; // why lnsize must be set to 1??
    lines[lncnt].start_index = 0;
    while (cnt <= size)
    {
      if(buf[cnt] == '\n')
      {
         lines[lncnt].length = lnsize - 1;
         lncnt++;
	 lines[lncnt].start_index = cnt + 1;
         lnsize = 0;
      }
      ++lnsize;
      ++cnt;
    }

   //To find out each team's players start line no & index. 
   //To find each Inning's start line no and end line no.

   unsigned long temp;
   unsigned char i,j;
   Players teamPlayer;
   char *plr_str = "  players:";
   unsigned char plr_len = 10;
   Match_Innings matchInn;
   char *inn1_str = "- 1st innings:";
   char *inn2_str = "- 2nd innings:";
   unsigned char inn_str_len = 14;
   char *team_name_str = "  teams:";
   char team_name_len = 8;
   ContentT team1;
   ContentT team2;
   Metadata teams;
   InningT inn1, inn2;
   lncnt = 0;
   while(lncnt < nl){
	//To search for first player's line no
   	temp = lines[lncnt].start_index;
	for(i=0; buf[temp+i] == plr_str[i]; i++);

	if(i == plr_len){		// if '  players:' found set team1, team2 players nl; find index at player names appear;
		teamPlayer.team1_nl = lncnt + 2;
		teamPlayer.team2_nl = teamPlayer.team1_nl + 12; // skip 11 players and 1 teamName line
		j = 0;
		while(j < lines[lncnt+2].length){
			if(((buf[lines[lncnt+2].start_index+j] >= 'A') && (buf[lines[lncnt+2].start_index+j] <= 'Z')) ){
				teamPlayer.start_index = j;
				break;
			}
			j++;
		}
	}
	// Check 1st inning started
	for(i=0; buf[temp+i] == inn1_str[i]; i++);
	if(i == inn_str_len) inn1.start = lncnt + 3;

	// Check if 2nd inning started
	//printf("\nCheck inn2_str: lncnt: %ld", lncnt);
	for(i=0; buf[temp+i] == inn2_str[i]; i++);
	if(i == inn_str_len){		//if yes end 1st inn and start 2nd inn
		inn1.end = lncnt-1;
		inn2.start = lncnt + 3;
		inn2.end = nl-1;
	}

	//To find 'teams:' then init teamdata with team names
	for(i=0; buf[temp+i] == team_name_str[i]; i++);
	if(i == team_name_len){
		team1.nl = lncnt + 1;
		team2.nl = lncnt + 2;
		j = 0;
		while(j < lines[lncnt+2].length){
			if(((buf[lines[team1.nl].start_index+j] >= 'A') && (buf[lines[team1.nl].start_index+j] <= 'Z'))){
			team1.start = j;
			team2.start = j;
			break;
			}
			j++;
		}
	}
	lncnt++;
   }
	teams.team1 = team1;
	teams.team2 = team2;
   // Printing Team Names
   printf("\n----------------|--|-------------\n");
   printf("\nteam1 Name: ");
   j=0;
   i=buf[lines[teams.team1.nl].start_index + teams.team1.start];
   while(i != '\n' ) {
   	printf("%c", i);
	j++;
	i = buf[lines[teams.team1.nl].start_index + j + teams.team1.start];
   }
   j=0;
   printf("\nteam2 Name: ");
   i=buf[lines[teams.team2.nl].start_index + teams.team2.start];
   while(i != '\n') {
   	printf("%c", i);
	j++;
	i = buf[lines[teams.team2.nl].start_index + j + teams.team2.start];
   }
   // Printing team 1 Player Names
   printf("\n----------------|--|-------------\n");
   printf("\nTeam1 Players: \n");
   j=0;
   for(int k=0; k<11; k++){
	   j=0;
	   for(i=buf[lines[teamPlayer.team1_nl + k].start_index + teamPlayer.start_index]; i != '\n'; ){
		   printf("%c", i);
		   j++;
		   i = buf[lines[teamPlayer.team1_nl + k].start_index + teamPlayer.start_index + j];
	}
	   printf("\n");

   }
   // Printing team 2 Player Names
   j=0;
   printf("\nTeam2 Player Names: \n");
   for(int k=0; k<11; k++){
	   j=0;
	   for(i=buf[lines[teamPlayer.team2_nl + k].start_index + teamPlayer.start_index]; i != '\n'; ){
		   printf("%c", i);
		   j++;
		   i = buf[lines[teamPlayer.team2_nl + k].start_index + teamPlayer.start_index + j];
	}
	   printf("\n");

   }
   matchInn.inn1 = inn1;
   matchInn.inn2 = inn2;
   printf("\n----------------|--|-------------\n");
   printf("\nInning 1 Start: %d, End: %d", matchInn.inn1.start+1, matchInn.inn1.end+1);
   printf("\nInning 2 Start: %d, End: %d", matchInn.inn2.start+1, matchInn.inn2.end+1);
  //To find out over count of first inning 
   char *del_str = "    - ";
   unsigned int m;
   unsigned char del_str_len = 6;
   unsigned char overcnt=0;
   lncnt = inn1.start;
   while(lncnt <= inn1.end){
   	temp = lines[lncnt].start_index;
	for(i=0; buf[temp+i] == del_str[i]; i++);
	m = temp+i;
	if(i == del_str_len){
		if(buf[m] >='0' && buf[m] <= '9') m++;
		if(buf[m] >='0' && buf[m] <= '9') m++;
		if(buf[m] == '.') m++;
		if(buf[m] =='1') 
			overcnt++;
	}
   	lncnt++;
   }
   inn1.novers = overcnt;
   //Over count of 2nd inning
   lncnt = inn2.start;
   overcnt = 0;
   while(lncnt <= inn2.end){
   	temp = lines[lncnt].start_index;
	for(i=0; buf[temp+i] == del_str[i]; i++);
	m = temp+i;
	if(i == del_str_len){
		if(buf[m] >='0' && buf[m] <= '9') m++;
		if(buf[m] >='0' && buf[m] <= '9') m++;
		if(buf[m] == '.') m++;
		if(buf[m] =='1') 
			overcnt++;
	}
   	lncnt++;
   }
   inn2.novers = overcnt;
   OverT *inn1_ovr = malloc(inn1.novers * sizeof(OverT));
   OverT *inn2_ovr = malloc(inn2.novers * sizeof(OverT));
   inn1.overs = inn1_ovr;
   inn2.overs = inn2_ovr;
   printf("\n----------------|--|-------------\n");
   printf("\ninn1.novers: %d, inn2.novers: %d", inn1.novers, inn2.novers);
   //To find del count in each over and to initialize inn*_ovr
   //For Inning 1
   char *bowler_str = "        bowler:";
   unsigned char bowler_str_len = 15;
   inn1_ovr[0].start = inn1.start;
   inn1_ovr[0].over_no = 1;
   lncnt = inn1.start + 1;
   unsigned char over_no = 0;
   unsigned char delcnt = 1;
   while(lncnt <= inn1.end){
   	temp = lines[lncnt].start_index;
	for(i=0; buf[temp+i] == del_str[i]; i++);
	m = temp+i;
	if(i == del_str_len){
		if(buf[m] >='0' && buf[m] <= '9')
			m++;
		if(buf[m] >='0' && buf[m] <= '9')
			m++;
		if(buf[m] == '.')
			m++;
		if(buf[m] =='1'){
			inn1.overs[over_no].ndel = delcnt;
			over_no += 1;
			inn1.overs[over_no].over_no = over_no + 1;
			inn1.overs[over_no].start = lncnt;
			
			delcnt = 1;
		} else {
			delcnt++;
		}
	}

	// Find Bowler Name Line
	for(i=0; buf[temp+i] == bowler_str[i]; i++);
	if(i == bowler_str_len){
		inn1.overs[over_no].bowler.nl = lncnt;
		inn1.overs[over_no].bowler.start = i+1;
	}
   	lncnt++;
   }
   inn1_ovr[over_no].ndel = delcnt; // To set Last Over del count
   
   //For Inning 2
   over_no = 0;
   delcnt = 1;
   lncnt = inn2.start + 1;
   inn2_ovr[0].start = inn2.start;
   inn2_ovr[0].over_no = 1;

   while(lncnt <= inn2.end){
   	temp = lines[lncnt].start_index;
	for(i=0; buf[temp+i] == del_str[i]; i++);
	m = temp+i;
	if(i == del_str_len){
		if(buf[m] >='0' && buf[m] <= '9')
			m++;
		if(buf[m] >='0' && buf[m] <= '9')
			m++;
		if(buf[m] == '.')
			m++;
		if(buf[m] =='1'){
			inn2_ovr[over_no].ndel = delcnt;
			over_no += 1;
			inn2_ovr[over_no].start = lncnt;
			inn2_ovr[over_no].over_no = over_no + 1;
			delcnt = 1;
		
		} else {
			delcnt++;
		}
	}
	
	// Find Bowler Name Line
	for(i=0; buf[temp+i] == bowler_str[i]; i++);
	if(i == bowler_str_len){
		inn2.overs[over_no].bowler.nl = lncnt;
		inn2.overs[over_no].bowler.start = i+1;
	}
   	lncnt++;
   }
   inn2_ovr[over_no].ndel = delcnt;

   // to allocate memory for each del according to ndel of each over
   // set all del wicket, del_type(extras) attribute to 0(Means No data; can't set to negative due to unsigned type)
   for(i = 0; i < inn1.novers; i++){
   	inn1.overs[i].ds = malloc(inn1.overs[i].ndel * sizeof(DelT));
	for(j=0; j<inn1.overs[i].ndel; j++){
		inn1.overs[i].ds[j].wicket_name.nl = 0;
	        inn1.overs[i].ds[j].wicket_name.start = 0;
       		inn1.overs[i].ds[j].del_type.nl = 0;
 		inn1.overs[i].ds[j].del_type.start = 0;		
	}
   }
   // To set del value indexes
   // Inning 1
   
   char *stkr_str = "        batsman:";
   char stkr_str_len = 16;
   char *non_stkr_str = "        non_striker:";
   char non_stkr_str_len = 20;
   char *run_str = "          total:";
   char run_str_len = 16;
   char *extras_str = "        extras:\n";
   char extras_str_len = 16;
   char *wicket_str = "          player_out:";
   char wicket_str_len = 21;

   inn1.overs[0].ds[0].del_no = 1;
   inn1.overs[0].ds[0].start = inn1.start;
   lncnt = inn1.start + 1;
   over_no = 0;
   delcnt = 1;
   while(lncnt <= inn1.end){
   	temp = lines[lncnt].start_index;
	for(i=0; buf[temp+i] == del_str[i]; i++);
	m = temp+i;
	if(i == del_str_len){
		if(buf[m] >='0' && buf[m] <= '9') m++;
		if(buf[m] >='0' && buf[m] <= '9') m++;
		if(buf[m] == '.') m++;
		if(buf[m] =='1') {
			over_no++;
			delcnt = 1;

		}
		else {
			delcnt++;
		}
		inn1.overs[over_no].ds[delcnt-1].del_no = delcnt;
		inn1.overs[over_no].ds[delcnt-1].start = lncnt;
		inn1.overs[over_no].ds[delcnt-1].wicket_name.nl = 0;
		inn1.overs[over_no].ds[delcnt-1].wicket_name.start = 0;
	}
	// striker Name
	for(i=0; buf[temp+i] == stkr_str[i]; i++);
	if(i == stkr_str_len){
		inn1.overs[over_no].ds[delcnt-1].striker.nl = lncnt;
		inn1.overs[over_no].ds[delcnt-1].striker.start = i+1;
	}
	// Non Striker Name
	for(i=0; buf[temp+i] == non_stkr_str[i]; i++);
	if(i == non_stkr_str_len){
		inn1.overs[over_no].ds[delcnt-1].non_striker.nl = lncnt;
		inn1.overs[over_no].ds[delcnt-1].non_striker.start = i+1;
	}
	// runs of each del
	for(i=0; buf[temp+i] == run_str[i]; i++);
	if(i == run_str_len){
		inn1.overs[over_no].ds[delcnt-1].runs.nl = lncnt;
		inn1.overs[over_no].ds[delcnt-1].runs.start = i+1;
	}
	// extras
	for(i=0; buf[temp+i] == extras_str[i]; i++);
		j = 0;
	if(i == extras_str_len){
		inn1.overs[over_no].ds[delcnt-1].del_type.nl = lncnt+1;
		while(j < lines[lncnt+1].length){
			if(((buf[lines[lncnt+1].start_index+j] >= 'a') && (buf[lines[lncnt+1].start_index+j] <= 'z'))){
				inn1.overs[over_no].ds[delcnt-1].del_type.start = j;
				break;
			}
			j++;
		}
	}
	// wicket Batsman Name
	for(i=0; buf[temp+i] == wicket_str[i]; i++);
	if(i == wicket_str_len){
		inn1.overs[over_no].ds[delcnt-1].wicket_name.nl = lncnt;
		inn1.overs[over_no].ds[delcnt-1].wicket_name.start = i+1;
	}

   	lncnt++;
   }
   printf("\n----------------|--|-------------\n");
   printf("\n1st Inning 2 overs data:");
   printf("\n1st Inning:");
   for(i=0; i<2; i++){
   	for(j=0; j < inn1.overs[i].ndel; j++){
	   printf("\n\tDel: %d.%d, Line Start: %d", inn1.overs[i].over_no-1, inn1.overs[i].ds[j].del_no, inn1.overs[i].ds[j].start);
	   printf("\n\t\tBatsman Name: ");
	   m = lines[inn1.overs[i].ds[j].striker.nl].start_index + inn1.overs[i].ds[j].striker.start;
	   while(buf[m] != '\n'){
		   printf("%c", buf[m]);
		   m++;
	   }
	   printf("\n\t\tNon Striker Name: ");
	   m = lines[inn1.overs[i].ds[j].non_striker.nl].start_index + inn1.overs[i].ds[j].non_striker.start;
	   while(buf[m] != '\n'){
		   printf("%c", buf[m]);
		   m++;
	   }
	   printf("\n\t\tBowler Name: ");
	   m = lines[inn1.overs[i].bowler.nl].start_index + inn1.overs[i].bowler.start;
	   while(buf[m] != '\n'){
		   printf("%c", buf[m]);
		   m++;
	   }
	   printf("\n\t\tRuns: %c", buf[lines[inn1.overs[i].ds[j].runs.nl].start_index + inn1.overs[i].ds[j].runs.start]);
	   if(inn1.overs[i].ds[j].del_type.nl != 0){
	   	printf("\n\t\tExtras: ");
	   	m = lines[inn1.overs[i].ds[j].del_type.nl].start_index + inn1.overs[i].ds[j].del_type.start;
	   	while(buf[m] != '\n'){
		   printf("%c", buf[m]);
		   m++;
	   	}
	   }
	   if(inn1.overs[i].ds[j].wicket_name.nl != 0){
	   	printf("\n\t\tWicket Name: ");
	   	m = lines[inn1.overs[i].ds[j].wicket_name.nl].start_index + inn1.overs[i].ds[j].wicket_name.start;
	   	while(buf[m] != '\n'){
		   	printf("%c", buf[m]);
		  	m++;
	   	}
	   }
		
	}
	
   }

   for(i = 0; i < inn2.novers; i++){
   	inn2.overs[i].ds = malloc(inn2.overs[i].ndel * sizeof(DelT));
	for(j=0; j<inn1.overs[i].ndel; j++){
		inn2.overs[i].ds[j].wicket_name.nl = 0;
	        inn2.overs[i].ds[j].wicket_name.start = 0;
       		inn2.overs[i].ds[j].del_type.nl = 0;
 		inn1.overs[i].ds[j].del_type.start = 0;		
	}
   }
   //2nd inning each del data:
   inn2.overs[0].ds[0].del_no = 1;
   inn2.overs[0].ds[0].start = inn2.start;
   lncnt = inn2.start + 1;
   over_no = 0;
   delcnt = 1;
   while(lncnt <= inn2.end){
   	temp = lines[lncnt].start_index;
	for(i=0; buf[temp+i] == del_str[i]; i++);
	m = temp+i;
	if(i == del_str_len){
		if(buf[m] >='0' && buf[m] <= '9') m++;
		if(buf[m] >='0' && buf[m] <= '9') m++;
		if(buf[m] == '.') m++;
		if(buf[m] =='1') {
			over_no++;
			delcnt = 1;

		}
		else {
			delcnt++;
		}
		inn2.overs[over_no].ds[delcnt-1].del_no = delcnt;
		inn2.overs[over_no].ds[delcnt-1].start = lncnt;
		inn2.overs[over_no].ds[delcnt-1].wicket_name.nl = 0;
		inn2.overs[over_no].ds[delcnt-1].wicket_name.start = 0;
	}
	// striker Name
	for(i=0; buf[temp+i] == stkr_str[i]; i++);
	if(i == stkr_str_len){
		inn2.overs[over_no].ds[delcnt-1].striker.nl = lncnt;
		inn2.overs[over_no].ds[delcnt-1].striker.start = i+1;
	}
	// Non Striker Name
	for(i=0; buf[temp+i] == non_stkr_str[i]; i++);
	if(i == non_stkr_str_len){
		inn2.overs[over_no].ds[delcnt-1].non_striker.nl = lncnt;
		inn2.overs[over_no].ds[delcnt-1].non_striker.start = i+1;
	}
	// runs of each del
	for(i=0; buf[temp+i] == run_str[i]; i++);
	if(i == run_str_len){
		inn2.overs[over_no].ds[delcnt-1].runs.nl = lncnt;
		inn2.overs[over_no].ds[delcnt-1].runs.start = i+1;
	}
	// extras
	for(i=0; buf[temp+i] == extras_str[i]; i++);
		j = 0;
	if(i == extras_str_len){
		inn2.overs[over_no].ds[delcnt-1].del_type.nl = lncnt+1;
		while(j < lines[lncnt+1].length){
			if(((buf[lines[lncnt+1].start_index+j] >= 'a') && (buf[lines[lncnt+1].start_index+j] <= 'z'))){
				inn2.overs[over_no].ds[delcnt-1].del_type.start = j;
				break;
			}
			j++;
		}
	}
	// wicket Batsman Name
	for(i=0; buf[temp+i] == wicket_str[i]; i++);
	if(i == wicket_str_len){
		inn2.overs[over_no].ds[delcnt-1].wicket_name.nl = lncnt;
		inn2.overs[over_no].ds[delcnt-1].wicket_name.start = i+1;
	}

   	lncnt++;
   }
   printf("\n----------------|--|-------------\n");
   printf("\n2nd Inning 2 overs data:");
   printf("\n2nd Inning:");
   for(i=0; i<2; i++){
   	for(j=0; j < inn2.overs[i].ndel; j++){
	   printf("\n\tDel: %d.%d, Line Start: %d", inn2.overs[i].over_no-1, inn2.overs[i].ds[j].del_no, inn2.overs[i].ds[j].start);
	   printf("\n\t\tBatsman Name: ");
	   m = lines[inn2.overs[i].ds[j].striker.nl].start_index + inn2.overs[i].ds[j].striker.start;
	   while(buf[m] != '\n'){
		   printf("%c", buf[m]);
		   m++;
	   }
	   printf("\n\t\tNon Striker Name: ");
	   m = lines[inn2.overs[i].ds[j].non_striker.nl].start_index + inn2.overs[i].ds[j].non_striker.start;
	   while(buf[m] != '\n'){
		   printf("%c", buf[m]);
		   m++;
	   }
	   printf("\n\t\tBowler Name: ");
	   m = lines[inn2.overs[i].bowler.nl].start_index + inn2.overs[i].bowler.start;
	   while(buf[m] != '\n'){
		   printf("%c", buf[m]);
		   m++;
	   }
	   printf("\n\t\tRuns: %c", buf[lines[inn2.overs[i].ds[j].runs.nl].start_index + inn2.overs[i].ds[j].runs.start]);
	   if(inn2.overs[i].ds[j].del_type.nl != 0){
	   	printf("\n\t\tExtras: ");
	   	m = lines[inn2.overs[i].ds[j].del_type.nl].start_index + inn2.overs[i].ds[j].del_type.start;
	   	while(buf[m] != '\n'){
		   printf("%c", buf[m]);
		   m++;
	   	}
	   }
	   if(inn2.overs[i].ds[j].wicket_name.nl != 0){
	   	printf("\n\t\tWicket Name: ");
	   	m = lines[inn2.overs[i].ds[j].wicket_name.nl].start_index + inn2.overs[i].ds[j].wicket_name.start;
	   	while(buf[m] != '\n'){
		   	printf("%c", buf[m]);
		  	m++;
	   	}
	   }
		
	}
	
   }
	printf("\n---------End---------\n");
//---------------------------------------------------------------------------------------

    free(lines); //finally free the allocated memory
    free(buf);
    return 0;
}

