#!/usr/bin/env python3
'''
描述：这是一个将 json 格式的文本转为游戏可读取格式的脚本。
注意：脚本内容需要与 C 代码中所有以 CreateByFile 结尾的函数同步更新。
'''
import json
import sys
import click


def cvt_app(data: dict):
    datastr = ""
    datastr += str(data["windowTitle"]) + '\n'
    datastr += str(data["windowX"]) + '\n'
    datastr += str(data["windowY"]) + '\n'
    datastr += str(data["windowH"]) + '\n'
    datastr += str(data["windowW"]) + '\n'
    datastr += str(data["windowFlags"]) + '\n'
    datastr += str(data["backgroundColor"]["r"]) + '\n'
    datastr += str(data["backgroundColor"]["g"]) + '\n'
    datastr += str(data["backgroundColor"]["b"]) + '\n'
    datastr += str(data["backgroundColor"]["a"]) + '\n'
    datastr += str(data["input_A"]) + '\n'
    datastr += str(data["input_B"]) + '\n'
    datastr += str(data["input_L"]) + '\n'
    datastr += str(data["input_R"]) + '\n'
    datastr += str(data["input_Start"]) + '\n'
    datastr += str(data["input_Select"]) + '\n'
    datastr += str(data["input_Up"]) + '\n'
    datastr += str(data["input_Down"]) + '\n'
    datastr += str(data["input_Left"]) + '\n'
    datastr += str(data["input_Right"]) + '\n'
    return datastr


def cvt_audiosound(data: dict):
    datastr = ""
    datastr += str(data["soundCnt"]) + '\n'
    for i in range(data["soundCnt"]):
        datastr += str(data["sounds"][i]) + '\n'
    return datastr


def cvt_audiomusic(data: dict):
    datastr = ""
    datastr += str(data["music"]) + '\n'
    datastr += str(data["loop"]) + '\n'
    datastr += str(data["channel"]) + '\n'
    return datastr


def cvt_font_m(data: dict):
    datastr = ""
    datastr += str(data["fontNum"]) + '\n'
    for i in range(data["fontNum"]):        
        datastr += str(data["fonts"][i]["ptsize"]) + '\n'
        datastr += str(data["fonts"][i]["fontPath"]) + '\n'        
    return datastr


def cvt_player_object(data: dict):
    datastr = ""
    datastr += str(data["speed"]) + '\n'
    datastr += str(data["sprite"]) + '\n'
    datastr += str(data["startPosX"]) + '\n'
    datastr += str(data["startPosY"]) + '\n'
    datastr += str(data["radius"]) + '\n'
    datastr += str(data["shooterNum"]) + '\n'
    for i in range(data["shooterNum"]):
        datastr += str(data["shooters"][i]["maxBulletNum"]) + '\n'
        datastr += str(data["shooters"][i]["offsetX"]) + '\n'
        datastr += str(data["shooters"][i]["offsetY"]) + '\n'
        datastr += str(data["shooters"][i]["direction"]) + '\n'
        datastr += str(data["shooters"][i]["speed"]) + '\n'
        datastr += str(data["shooters"][i]["shootInterval"]) + '\n'
        datastr += str(data["shooters"][i]["bulletTexturePath"]) + '\n'
        datastr += str(data["shooters"][i]["damage"]) + '\n'
        datastr += str(data["shooters"][i]["radius"]) + '\n'
    return datastr


def cvt_sprite(data: dict):
    datastr = ""
    datastr += str(data["frameCnt"]) + '\n'
    for i in range(data["frameCnt"]):
        datastr += str(data["frames"][i]) + '\n'
    datastr += str(data["tickPerFrame"]) + '\n'
    datastr += str(data["loop"]) + '\n'
    return datastr


def cvt_textline(data: dict):
    datastr = ""
    datastr += str(data["maxCharCnt"]) + '\n'
    datastr += str(data["scriptPath"]) + '\n'
    datastr += str(data["textColor"]["r"]) + '\n'
    datastr += str(data["textColor"]["g"]) + '\n'
    datastr += str(data["textColor"]["b"]) + '\n'
    datastr += str(data["textColor"]["a"]) + '\n'
    datastr += str(data["effect"]) + '\n'
    datastr += str(data["align"]) + '\n'
    datastr += str(data["fontIdx"]) + '\n'
    datastr += str(data["tickPerChar"]) + '\n'
    return datastr


@click.command()
@click.argument(
    'src',
    type=click.Choice([
        "app",
        "audiosound",
        "audiomusic",
        "font_m",        
        "player_object",
        "sprite",
        "textline",
    ])
)
def main(src):
    '''
    描述：将 src.json 文件转换为游戏程序可读取的格式，输出到 src.txt 文件中。
    '''
    datastr = ""
    with open(f"{src}.json", "r", encoding="utf-8") as f:
        data: dict = json.load(f)
        if src == "app":
            datastr = cvt_app(data)
        if src == "audiosound":
            datastr = cvt_audiosound(data)
        if src == "audiomusic":
            datastr = cvt_audiomusic(data)            
        if src == "player_object":
            datastr = cvt_player_object(data)
        if src == "sprite":
            datastr = cvt_sprite(data)            
        if src == "font_m":
            datastr = cvt_font_m(data)
        if src == "textline":
            datastr = cvt_textline(data)

    with open(f"{src}.txt", "w", encoding="utf-8") as f:
        f.write(datastr)

if __name__ == "__main__":
    main()
