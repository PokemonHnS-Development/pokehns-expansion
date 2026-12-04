@ Hoenn & Seek (Dec 3): Mom buys 15 of an item and 75 berries at a time, so her calls
@ name what she bought and how many (VAR_MOM_GIFT_ITEM / VAR_MOM_GIFT_QUANTITY), as
@ "SUPER POTION ×15" like the bag shows it (this engine's plural names come out as
@ "SUPER POTIONs" and "Persim Berries").
EventScript_MomGiftCall_Item::
	lockall
	buffernumberstring STR_VAR_1, VAR_MOM_GIFT_QUANTITY
	bufferitemname STR_VAR_2, VAR_MOM_GIFT_ITEM
	pokenavcall Mom_Text_GiftCall_Item
	waitmessage
	delay 30
	clearflag FLAG_MOM_HAS_GIFT
	releaseall
	end

EventScript_MomGiftCall_Berry::
	lockall
	buffernumberstring STR_VAR_1, VAR_MOM_GIFT_QUANTITY
	bufferitemname STR_VAR_2, VAR_MOM_GIFT_ITEM
	pokenavcall Mom_Text_GiftCall_Berry
	waitmessage
	delay 30
	clearflag FLAG_MOM_HAS_GIFT
	releaseall
	end

EventScript_MomGiftCall_Decoration::
	lockall
	bufferdecorationname STR_VAR_1, VAR_MOM_GIFT_ITEM
	pokenavcall Mom_Text_GiftCall_Decoration
	waitmessage
	delay 30
	clearflag FLAG_MOM_HAS_GIFT
	releaseall
	end

Mom_Text_GiftCall_Item:
	.string "MOM: Hi, sweetie!\p"
	.string "Your savings added up, so I\n"
	.string "stocked up on something nice!\p"
	.string "{STR_VAR_2} ×{STR_VAR_1}!\p"
	.string "I sent them to your PC.\n"
	.string "Take care!$"

Mom_Text_GiftCall_Berry:
	.string "MOM: Hi, sweetie!\p"
	.string "The store had a big sale on\n"
	.string "BERRIES, so I stocked up!\p"
	.string "{STR_VAR_2} ×{STR_VAR_1}!\p"
	.string "I sent them to your PC.\n"
	.string "Take care!$"

Mom_Text_GiftCall_Decoration:
	.string "MOM: Hi, sweetie!\p"
	.string "I bought a {STR_VAR_1}\n"
	.string "for your room!\p"
	.string "Check your DECORATIONS when you\n"
	.string "come home. Take care!$"
