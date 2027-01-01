return {
	nelua_in = "./nelua_src",
	nelua_out = "./source",
	target = "3ds",
	title = "Your App Name",
	author = "You",
	description = "What your app is/does here",
	icon = "icon.png", --ffmpeg converts it to the right format and size
	version = "1.0.0",
	install_to_nand = false,
	banner="icon.png", -- you dont have to worry to much it resizes automaticly thanks to ffmpeg
	banner_sound="sound.mp3", -- same here ffmpeg takes care of it
	rsf = {
		product_code = "CTR-P-NELU",
		unique_id = 0xF0000,
	}
}
