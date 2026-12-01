@ Hoenn & Seek 2.1.3: small changes from Bryan's notes after 2.1 (Dec 1).

@ The BUG-CATCHING CONTEST is held on TUESDAYS, THURSDAYS and SATURDAYS, as in
@ HeartGold and SoulSilver, once each contest day (the gate sets
@ FLAG_DAILY_BUG_CONTEST_COMPLETED on the way in). Called by both attendants in
@ Gate_NationalPark_hns; ends the talk on any other day.
HoennSeek_EventScript_BugContestDay::
	specialvar VAR_RESULT, HoennIsBugContestDay
	goto_if_eq VAR_RESULT, FALSE, HoennSeek_EventScript_BugContestNotToday
	return

HoennSeek_EventScript_BugContestNotToday::
	msgbox HoennSeek_Text_BugContestNotToday, MSGBOX_DEFAULT
	releaseall
	end

HoennSeek_Text_BugContestNotToday:
	.string "The BUG-CATCHING CONTEST is held on\n"
	.string "TUESDAYS, THURSDAYS and SATURDAYS.\p"
	.string "Today is {STR_VAR_1}, so there's no\n"
	.string "contest. Please come back then!$"
