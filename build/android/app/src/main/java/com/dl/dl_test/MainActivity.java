package com.dl.dl_test;

import android.os.Bundle;
import android.os.Environment;
import android.view.View;

import com.google.androidgamesdk.GameActivity;

import java.io.File;

public class MainActivity extends GameActivity {
    static {
        System.loadLibrary("dl_test");


    }

    @Override
    protected void onCreate(Bundle savedInstanceState) {
        super.onCreate(savedInstanceState);

        // 私有内部存储
        String str_private = getFilesDir().getAbsolutePath();
        // 私有外部存储
        String str_storage;
        File file = getExternalFilesDir("");
        if(file != null)
            str_storage = file.getAbsolutePath();
        else
            str_storage = "";
        // 公共文件夹
        String str_public;
        File file1 = Environment.getExternalStoragePublicDirectory("");
        if(file1 != null)
            str_public = file1.getAbsolutePath();
        else
            str_public = "";

        SetStoragePath(str_private, str_storage, str_public);

        // 由于AAssetManager无法递归遍历所有文件，只能由Java复制副本到外部存储的assets目录（自己定的名字）
        AssetsCopyer.releaseAssets(this, "", str_storage + "/assets");
    }

    native void SetStoragePath(String str_private, String str_storage, String str_public);

    @Override
    public void onWindowFocusChanged(boolean hasFocus) {
        super.onWindowFocusChanged(hasFocus);

        if (hasFocus) {
            hideSystemUi();
        }
    }

    private void hideSystemUi() {
        View decorView = getWindow().getDecorView();
        decorView.setSystemUiVisibility(
                View.SYSTEM_UI_FLAG_IMMERSIVE_STICKY
                        | View.SYSTEM_UI_FLAG_LAYOUT_STABLE
                        | View.SYSTEM_UI_FLAG_LAYOUT_HIDE_NAVIGATION
                        | View.SYSTEM_UI_FLAG_LAYOUT_FULLSCREEN
                        | View.SYSTEM_UI_FLAG_HIDE_NAVIGATION
                        | View.SYSTEM_UI_FLAG_FULLSCREEN
        );
    }
}