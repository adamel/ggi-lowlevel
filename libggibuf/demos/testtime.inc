
/* Timing helper routines
 */
static struct timeval test_start_time;
   
static void TestStart(void)
{
	ggCurTime(&test_start_time);
}	/* TestStart */


static int TestTime(void)       /* result is in seconds */
{
	int seconds;
	int micros; 

	struct timeval cur_time;

	ggCurTime(&cur_time);

	seconds = cur_time.tv_sec  - test_start_time.tv_sec;
	micros  = cur_time.tv_usec - test_start_time.tv_usec;
  
	if (micros < 0) {  
		micros += 1000000;
		seconds--;
	}	/* if */

	return seconds;
}	/* TestTime */

