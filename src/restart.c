#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#define ERR (1)
#define MAXFS 486000  //485588
#define MINFS 27020  //27021
#define MAXLINECNT 22300  //22256
#define MINLINECNT 160   //166
#define MINLL 3
#define MAXLL 75
#define MAXIDT 10
#define MINIDT 0
#define MINUS_1 255
#define KEYS { "1st innings", "2nd innings", "balls_per_over", "batsman", "bowler", "by", "byes", "created", "data_version", "dates", "decision", "deliveries", "extras", "fielders", "gender", "info", "innings", "kind", "legbyes", "match_type", "meta", "noballs", "non_striker", "outcome", "overs", "people", "player_of_match", "player_out", "players", "registry", "revision", "runs", "team", "teams", "toss", "total", "umpires", "venue", "wicket", "wides", "winner" };
#define INNKEYIDX 16
#define PLRKEYIDX 28
#define TMKEYIDX 33
#define TOSSKEYIDX 34
#define NSTKRKEYIDX 22
#define BTKEYIDX 3
#define BLRKEYIDX 4
#define NOOFKEYS 41
#define LINESTARTCHAR " -"  // or english alphabets
#define STLEN 2
#define ENDLEN 3
#define LINEENDCHAR ":)'"  // or english alphabets
#define PLRCNTPERTEAM 11

typedef struct _lineT{
	unsigned int stIdx;
	unsigned char length, idt, keyIdx;
}LineT;
typedef struct _contentT{
	unsigned long nl; //line number of content line
	unsigned char start;
}ContentT;
typedef struct _players{ // will store the line number and starting index of a each teams 1st player.
	unsigned char np;
	ContentT teamName;
}PlayersT;
typedef struct _delT{
	unsigned short stnl;
	ContentT stkr, nstkr;
	unsigned char del_no;
	ContentT dType, runs, wkt;
}DelT;
typedef struct _overT{
	DelT *ds;
	unsigned char over_no, ndel;
	ContentT blr;
}OverT;

typedef struct _inningT{
	OverT *overs;
	ContentT team;
	unsigned char novr;
	unsigned long stnl, endnl;
}InningT;
typedef struct _toss{
	unsigned char winrIdx;
	ContentT winr;
	ContentT dczn;
}TossT;
typedef struct _metadata{ //match summary
	ContentT *teamName;
	InningT *inn;
	TossT toss;
	PlayersT *plr;
}MatchData;
/*typedef struct summary{
  batT *batS;
  bowlT *bowlS;
  Player
  }SummaryT;*/

//---------------------------------------------------------------------------------------------------

typedef struct _byteV{
	unsigned  min, max, minLS, maxLS;
	char *f6;
	unsigned char esnchduf; // Flag bits to verify all chars of f6 are present in file.
}byteV;

typedef struct _lineV{
	unsigned min, max, minIdt, maxIdt;
	unsigned char *stChar, *endChar, *lisenmf;
}linesV;

typedef struct _keys{
	char **k;
	unsigned char *keysCnt, *len;
}KeysT;
typedef struct _teamV{
	unsigned char *playerf, plrCnt;
	unsigned char dcznCnt, winrCnt, tossf;
}teamV;
//---------------------------------------------------------------------------------------------------
int main(int aa, char **ab)
{
	if (aa != 2) {
		fprintf(stderr, "Usage: %s <input file name>\n", ab[0]);
		return 2;
	}
	//for(int iij = 1; iij < aa; iij++){
	//      printf("\n\n\t\t\t\t~~~~~~~~~~~~~~~~| Match No %d |~~~~~~~~~~~~~~~~~~~~~~\n\n", iij);
	size_t size;
	FILE *f = fopen(ab[1], "rb"); // open file in the so called binary mode
				      //FILE *f = fopen(ab[iij], "rb"); // open file in the so called binary mode
	if (!f) return ERR; // error opening fil
	if (fseek(f, 0, SEEK_END) != 0) {
		fclose(f); return ERR;
	}
	byteV byt;
	byt.min = MINFS, byt.max = MAXFS;
	size = ftell(f); //get the length of the input file
			 //--------------------------------------| Validating Size of File |--------------------------------//
	if((size < byt.min) || (size > byt.max)){
		printf("\n %ld File Size is not acceptable.", size);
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
	byt.f6 = ".-:0 E";
	byt.esnchduf = 0b00000000;
	char x,y,outFlag;
	byt.minLS = MINLINECNT, byt.maxLS = MAXLINECNT;
	unsigned long nl = 0, cnt = 0;
	while (cnt < size) {
		x = 0b00000001;
		if(buf[cnt] == '\n') nl += 1;
		else if(buf[cnt] == '.') byt.esnchduf = byt.esnchduf | 0b00000001; 
		else if(buf[cnt] == '-') byt.esnchduf = byt.esnchduf | 0b00000010;
		else if(buf[cnt] == ':') byt.esnchduf = byt.esnchduf | 0b00000100; 
		else if(buf[cnt] >='0' && buf[cnt] <= '9') byt.esnchduf = byt.esnchduf | 0b00001000;
		else if(buf[cnt] == ' ') byt.esnchduf = byt.esnchduf | 0b00010000;
		else if(((buf[cnt] >= 'A') && (buf[cnt] <= 'Z')) || ((buf[cnt] >= 'a') && (buf[cnt] <= 'z'))) byt.esnchduf = byt.esnchduf | 0b00100000;
		else if(buf[cnt] == '\'' || buf[cnt] =='(' || buf[cnt] == ')' || buf[cnt] == '_') ;	// These are rare but do appear sometimes in file
		else printf("\nInvalid char: %c", buf[cnt]);
		cnt += 1;
	}
	if((nl < byt.minLS) || (nl > byt.maxLS)){
		printf("\nLine Count: %ld Not Allowed.\nCan't Proceed further.", nl);
		return ERR;
	}
	x = 0b00000001, y = 0b00000001, outFlag = 0;
	for(char i=0; i<6; i++){
		y = byt.esnchduf & y;
		if(x ^ y){
			outFlag = 1;
			printf("\nNecessary char |-->%c<--| missing.", byt.f6[i]);
		}
		x = x << 1;
		y = x;
	}
	if(outFlag == 1) { printf("\nCan't Proceed."); return ERR; }
	LineT *lines = malloc(nl * (sizeof(LineT))); // try to allocate sufficient space for the lines sequence

	printf("\nTotal number of lines is: %ld\n", nl);
	if (!lines) {
		fclose(f); return ERR;
	}

	cnt = 0; // we shall use the cnt again for our computation
	unsigned long lnsize = 1, lncnt = 0; 
	lines[lncnt].stIdx = 0;
	lines[lncnt].idt = 0;
	while (cnt < size-1) {
		if(buf[cnt] == '\n') {
			lines[lncnt].length = lnsize - 1;
			//printf("\nLine %ld idt: %d", lncnt, lines[lncnt].idt);
			lncnt += 1;
			y = 0;
			lines[lncnt].idt = 0;
			lines[lncnt].stIdx = cnt + 1;
			lnsize = 0;
		}
		else if(buf[cnt] == ' ' && (y == 0)){
			lines[lncnt].idt += 1;
		}
		else if(buf[cnt] != ' ') y = 1;
		lnsize += 1, cnt += 1;
	}
	lines[lncnt].length = lnsize-1;
	linesV linV;	// Lines Validation Object
	char *key[] = KEYS;
	KeysT keys;
	keys.keysCnt = (unsigned char*) malloc(NOOFKEYS * sizeof(unsigned char));
	keys.len = (unsigned char*) malloc(NOOFKEYS * sizeof(unsigned char));
	keys.k = key;
	linV.lisenmf = (char*) calloc(nl, sizeof(char));	// 6 Flags for each line
	linV.max = MAXLL, linV.min = MINLL, linV.minIdt = MINIDT, linV.maxIdt = MAXIDT;
	linV.stChar = LINESTARTCHAR, linV.endChar = LINEENDCHAR;
	unsigned long i,j,k;

	for(k=0; k < NOOFKEYS; k+=1){
		for(j=0; keys.k[k][j] != '\0'; j++);
		keys.len[k] = j;
		keys.keysCnt[k] = 0;
	}
	unsigned char bufKeyLen;
	MatchData match;
	match.inn = malloc(2 * sizeof(InningT));

	match.teamName = malloc(2 * sizeof(ContentT));
	unsigned long tempPlrnl, tempInnnl;
	for(lncnt=0; lncnt<nl; lncnt++){
		if((lines[lncnt].length < linV.min) || (lines[lncnt].length > linV.max)) linV.lisenmf[lncnt] = linV.lisenmf[lncnt] | 0b00100000; // Max/Min length failed.

		if((lines[lncnt].idt < linV.minIdt) || (lines[lncnt].idt > linV.maxIdt)) linV.lisenmf[lncnt] = linV.lisenmf[lncnt] | 0b00010000; // Max/Min idt failed.
		cnt = lines[lncnt].stIdx;
		for(x=0; x < STLEN; x++)
			if(buf[cnt] == linV.stChar[x])
				break;
		if((x==STLEN) && !(((buf[cnt] >= 'A') && (buf[cnt] <= 'Z')) || ((buf[cnt] >= 'a') && (buf[cnt] <= 'z')))){
			linV.lisenmf[lncnt] = linV.lisenmf[lncnt] | 0b00001000;		// Invalid Starting Char detected.
		}

		cnt = lines[lncnt].stIdx + lines[lncnt].length - 1;
		for(x=0; x < ENDLEN; x++)
			if(buf[cnt] == linV.endChar[x])
				break;
		if((x==ENDLEN) && !(((buf[cnt] >= 'A') && (buf[cnt] <= 'Z')) || ((buf[cnt] >= 'a') && (buf[cnt] <= 'z'))) && !(buf[cnt] >='0' && buf[cnt] <= '9')){
			linV.lisenmf[lncnt] = linV.lisenmf[lncnt] | 0b00000100;		// Invalid Ending Char detected.
		}
		i = lines[lncnt].stIdx + lines[lncnt].idt;	
		for(j=0; j<=lines[lncnt].length - lines[lncnt].idt; j+=1){
			if(buf[j+i] == ' ') cnt += 1;
			else if(buf[j+i] != ' ') cnt = 0;
			if(cnt>1) { 
				linV.lisenmf[lncnt] = linV.lisenmf[lncnt] | 0b00000010;    // Looking for Multispaces after indentation (Which is not allowed).
				break;
			}
		}

		if( (lines[lncnt].idt % 2) != 0) linV.lisenmf[lncnt] = linV.lisenmf[lncnt] | 0b00000001;	// idt is in multiples of 2 (- is not included as idt)
		i = lines[lncnt].stIdx + lines[lncnt].idt;	// To Check all Keys are present in File
		if(buf[i] == '-') i+=2;
		bufKeyLen = 0;
		for(j=0; j < (lines[lncnt].length - lines[lncnt].idt); j++) {
			if(buf[j+i] == ':'){
				bufKeyLen = j;
				break;
			}
		}
		y = 0, x = NOOFKEYS-1;
		outFlag = 0;
		lines[lncnt].keyIdx = MINUS_1;
		unsigned char small;
		while(y <= x){ 
			small = 1;
			k = (x+y)/2;
			if((bufKeyLen == keys.len[k]) && buf[i+bufKeyLen] == ':'){
				for(j=0 ; j < bufKeyLen; j++){
					if (keys.k[k][j] != buf[i+j])
						break;
				}
				if(j == bufKeyLen){
					//printf("\nlncnt: %ld, key: %s", lncnt, linV.keys[k]);
					keys.keysCnt[k] += 1;
					lines[lncnt].keyIdx = k;

					if(lines[lncnt].keyIdx == PLRKEYIDX)
						tempPlrnl = lncnt;			// Players: Line number
					else if(lines[lncnt].keyIdx == INNKEYIDX)
						tempInnnl = lncnt;			// Innings: Line number 
					else if(lines[lncnt].keyIdx == TOSSKEYIDX)
						match.toss.winr.nl = lncnt;
					else if(lines[lncnt].keyIdx == TMKEYIDX)
						match.teamName[0].nl = lncnt;
					break;
				}
			}
			for(j=0; keys.k[k][j] == buf[i+j]; j++);
			if(keys.k[k][j] < buf[i+j]){
				small = 0;
			}
			if(small) x = k-1;
			else y = k+1;
		}
	}

	for(lncnt=0; lncnt<nl; lncnt++){
		x = linV.lisenmf[lncnt], y = 0b00000001;
		if(x & y) printf("Line: %ld Indentation is not in 2's multiples.", lncnt); y = y<<1;
		if(x & y) printf("Line: %ld Multispaces present Other than Indentation.", lncnt); y = y<<1;
		if((x & y) && (lncnt != 0)) printf("\nLine: %ld Invalid Ending Character: %c", lncnt, buf[lines[lncnt].stIdx + lines[lncnt].length-1]); y = y<<1;
		if(x & y) printf("\nLine: %ld Invalid Starting Character: %c", lncnt, buf[lines[lncnt].stIdx]); y = y<<1;
		if(x & y) printf("\nLine: %ld Indentation: %d OUT OF BOUND.", lncnt, lines[lncnt].idt); y = y<<1;
		if(x & y) printf("\nLine: %ld length: %d Out Of Bound.", lncnt, lines[lncnt].length);
	}
	printf("\nThese Keys Present Multiple times in file. Cross-check if you intended to!");
	for(x = 0; x< NOOFKEYS; x+=1){
		if(keys.keysCnt[x] == 0) printf("\nKey: %s\t Not Present in File.", keys.k[x]);
		if(keys.keysCnt[x] > 1) printf("\nKey: %s", keys.k[x]);
	}

	for(lncnt=0; lncnt < nl; lncnt+=1){

	}
	//Team Name Validation
	for(cnt = match.teamName[0].nl, x=0; buf[lines[cnt+x+1].stIdx + lines[cnt].idt] == '-'; x++);
	if(x > 2){
		printf("\n Line: %ld --> Not acceptable: %d No. of Team names.", match.teamName[0].nl, x);
		return ERR;
	}
	else {
		match.teamName[0].nl = cnt+1;
		match.teamName[0].start = lines[cnt].idt+2;
		match.teamName[1].nl = cnt+2;
		match.teamName[1].start = lines[cnt].idt+2;
	}

	for(i=0; i<2; i++){
		cnt = lines[match.teamName[i].nl].stIdx + match.teamName[i].start;
		for(j=0; buf[cnt+j] != '\n'; j++){
			if(!(((buf[cnt+j] >= 'A') && (buf[cnt+j] <= 'Z')) || ((buf[cnt+j] >= 'a') && (buf[cnt+j] <= 'z'))) && (buf[cnt+j] != ' '))
				printf("\nLine: %ld, Team Name Format is wrong.", match.teamName[i].nl);
		}
	}
	if((lines[match.teamName[0].nl].length - match.teamName[0].start) < (lines[match.teamName[1].nl].length - match.teamName[1].start)){
		x = lines[match.teamName[0].nl].length - match.teamName[0].start;
		y = lines[match.teamName[1].nl].length - match.teamName[1].start;
	}
	else{		// To get small(x) and big(y) team name lengths to compare are they unique
		y = lines[match.teamName[0].nl].length - match.teamName[0].start;
		x = lines[match.teamName[1].nl].length - match.teamName[1].start;

	}
	unsigned char z;
	teamV timV;
	timV.dcznCnt=0, timV.winrCnt=0;
	i = lines[match.teamName[0].nl].stIdx - match.teamName[0].start;
	j = lines[match.teamName[1].nl].stIdx - match.teamName[1].start;
	for(z=0; z < x; z+=1){
		if(buf[i+z] != buf[j+z]) break;
	}
	if(z == y){
		printf("\nLine: %ld, Same Team name given for both teams.", match.teamName[0].nl); return ERR;
	}
	cnt = match.toss.winr.nl;
	char dczn_str[] = "decision", winr_str[] = "winner", *dczns[] = {"bat", "field"};
	char dczn_len = 8, winr_len = 6;
	for(x=0; (lines[cnt].idt+2) == lines[cnt+x+1].idt; x+=1){
		for(y=0; y<dczn_len; y+=1)
			if(buf[lines[cnt+x+1].stIdx + lines[cnt+x+1].idt+y] != dczn_str[y]) break;
		if((y == dczn_len) && (buf[lines[cnt+x+1].stIdx + lines[cnt+x+1].idt+y]==':')){
			timV.dcznCnt += 1;
			match.toss.dczn.nl = cnt+x+1;
			match.toss.dczn.start = lines[cnt+x+1].idt+y+2;

		}
		for(y=0; winr_len; y+=1)
			if(buf[lines[cnt+x+1].stIdx + lines[cnt+x+1].idt+y] != winr_str[y]) break;
		if((y == winr_len) && (buf[lines[cnt+x+1].stIdx + lines[cnt+x+1].idt+y] == ':')){
			timV.winrCnt += 1;
			match.toss.winr.nl = cnt+x+1;
			match.toss.winr.start = lines[cnt+x+1].idt+y+2;
		}
	}
	if(x > 2) printf("\nLine: %ld, More than expected 2 subsections in Toss. Check ", cnt);
	if(timV.dcznCnt > 1) printf("\nLine: %ld, Decision mentioned %d times.", match.toss.dczn.nl, timV.dcznCnt);
	if(timV.winrCnt > 1) printf("\nLine: %ld, Toss Winner Name mentioned %d times.", match.toss.winr.nl, timV.winrCnt);
	outFlag = 0;
	for(i=0; i<2; i+=1){
		x = lines[match.teamName[i].nl].length - match.teamName[i].start;
		y = lines[match.toss.winr.nl].length - match.toss.winr.start;
		for(z=0; z < x; z++)
			if(buf[lines[match.teamName[i].nl].stIdx+match.teamName[i].start+y] != buf[lines[match.toss.winr.nl].stIdx+match.toss.winr.start+y]) break;
		if(z == y){
			match.toss.winrIdx = i;
			outFlag =1;
		}
	}
	if(outFlag ==0){
		printf("\nLine: %ld, Toss Winning team is not listed as teams of the game.", match.toss.winr.nl);
	}


	// If everything goes right 2 teams and x no of players in those teams
	// Each team name would be right above players names list
	match.plr = malloc(2 * sizeof(PlayersT));
	for(i = 1, k=0; (lines[tempPlrnl].idt+2) == lines[tempPlrnl+i].idt; k+=1){
		match.plr[k].teamName.nl = tempPlrnl+i;
		match.plr[k].teamName.start = lines[tempPlrnl+i].idt;
		for(j=0, x=0; buf[lines[tempPlrnl+i+j+1].stIdx + lines[tempPlrnl+i].idt] == '-'; j+=1) x+=1;	// higher 4bit 1st team nplayers, lower 4bit 2nd team nplayers
		i = i+j+1;											// Go to next team name (j->prev nplayer, 1->teamName line)
		match.plr[k].np = x;
	}
	
	if(k>2){ 
		printf("\nk = %ld, More than two team names listed.", k);
		return ERR;
	}
	if((x & 0b00001111) > PLRCNTPERTEAM) printf("\nMore than perimitted players listed in team 1.");
	if(((x & 0b11110000) >> 4) > PLRCNTPERTEAM) printf("\nMore than perimitted players listed in team 2.");
	// fwrite(buf+lines[match.plr[1].teamName.nl].stIdx+match.plr[0].teamName.start, 1, 10, stdout);
	x = 0;					// Count of No of innings
	for(i = tempInnnl; i < nl; i++){
		if(buf[lines[tempInnnl].stIdx + lines[tempInnnl].idt] == '-')
			x += 1;
	}
	match.inn = malloc(x * sizeof(InningT));
	for(i = tempInnnl; i < nl; i++){						// Count novers and set Inning data;
		if(buf[lines[tempInnnl].stIdx + lines[tempInnnl].idt] == '-')
			x += 1;
	}

	printf("\n"); return 0;
}
