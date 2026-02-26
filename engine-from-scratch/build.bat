set render=scr\engine\render\render.c scr\engine\render\render_init.c scr\engine\render\render_util.c
set io=C:\Game#1\engine-from-scratch\io\io.c
set config=scr\engine\config\config.c
set input=scr\engine\input\input.c
set time=scr\engine\time\time.c
set files=scr\glad.c scr\main.c scr\engine\global.c %render% %io% %config% %input% %time%
set libs=C:\Game#1\lib\SDL2main.lib C:\Game#1\lib\SDL2.lib

CL /Zi /I C:\Game#1\include %files% /link %libs% /OUT:firstgame.exe