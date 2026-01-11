package com.dl.project;

import android.content.res.Configuration;
import android.os.Bundle;
import android.os.Environment;
import android.util.Log;
import android.view.View;
import android.view.WindowManager;

import com.dl.dl_chess.BuildConfig;
import com.google.androidgamesdk.GameActivity;

import java.io.File;

public class MainActivity extends GameActivity {
    static String TAG = BuildConfig.DL_PROJECT_NAME;
    static {
        System.loadLibrary(TAG);
    }

    @Override
    protected void onCreate(Bundle savedInstanceState) {
        super.onCreate(savedInstanceState);

        // 文件系统
        initStoragePath();

        // Keep the screen on while the app is running
        getWindow().addFlags(WindowManager.LayoutParams.FLAG_KEEP_SCREEN_ON);
    }
    @Override
    protected void onStart() {
        super.onStart();
        Log.d(TAG, "onStart()被调用");
    }

    @Override
    protected void onResume() {
        super.onResume();
        Log.d(TAG, "onResume()被调用");
        DispatchOnResume();
    }

    @Override
    protected void onPause() {
        super.onPause();
        Log.d(TAG, "onPause()被调用");
        DispatchOnPause();
    }

    @Override
    protected void onStop() {
        super.onStop();
        Log.d(TAG, "onStop()被调用");
    }

    @Override
    protected void onDestroy() {
        super.onDestroy();
        Log.d(TAG, "onDestroy()被调用");
    }

    @Override
    protected void onRestart() {
        super.onRestart();
        Log.d(TAG, "onRestart()被调用");
    }

    @Override
    public void onConfigurationChanged(Configuration newConfig) {
        //
        super.onConfigurationChanged(newConfig);
        if (newConfig.orientation == Configuration.ORIENTATION_LANDSCAPE) {
            // 屏幕为横屏模式时的操作
            Log.d(TAG, "切换至横屏");
        } else if (newConfig.orientation == Configuration.ORIENTATION_PORTRAIT) {
            // 屏幕为竖屏模式时的操作
            Log.d(TAG, "切换至竖屏");
        }
    }
    @Override
    public void onWindowFocusChanged(boolean hasFocus)
    {
        super.onWindowFocusChanged(hasFocus);

        if (hasFocus) {
            hideSystemUi();
        }
    }
    //---------------------------C++接口-----------------------------------
    // 设置文件夹路径
    native void SetStoragePath(String str_private, String str_storage, String str_public);
    // onPause事件
    native void DispatchOnPause();
    // onResume事件
    native void DispatchOnResume();

    //---------------------------私有接口-----------------------------------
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

    private void initStoragePath()
    {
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
}