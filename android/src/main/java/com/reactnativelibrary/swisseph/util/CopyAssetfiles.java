package com.reactnativelibrary.swisseph.util;

import android.content.Context;
import android.content.res.AssetManager;
import android.util.Log;

import java.io.File;
import java.io.FileOutputStream;
import java.io.IOException;
import java.io.InputStream;
import java.io.OutputStream;

public class CopyAssetfiles {
    private static final String TAG = "SwissephAssets";

    private final String pattern;
    private final Context ct;

    public CopyAssetfiles(String pattern, Context ct) {
        this.pattern = pattern;
        this.ct = ct;
    }

    public void copy() {
        AssetManager assetManager = ct.getAssets();
        String[] files;
        try {
            files = assetManager.list("");
        } catch (IOException e) {
            Log.e(TAG, "Failed to get asset file list.", e);
            return;
        }
        if (files == null || files.length == 0) {
            Log.w(TAG, "No assets found to copy.");
            return;
        }

        File outdir = new File(ct.getFilesDir(), "ephe");
        if (!outdir.exists() && !outdir.mkdirs()) {
            Log.e(TAG, "Failed to create ephemeris directory: " + outdir);
            return;
        }

        for (String filename : files) {
            if (pattern == null || !filename.matches(pattern)) {
                continue;
            }

            File outFile = new File(outdir, filename);
            long assetSize = assetSize(assetManager, filename);
            // Skip only when the copied file matches the packaged asset, so an app
            // update replaces ephemeris files left behind by a previous version.
            if (assetSize > 0 && outFile.length() == assetSize) {
                continue;
            }
            copyAsset(assetManager, filename, outFile);
        }
    }

    private static long assetSize(AssetManager assetManager, String filename) {
        try (InputStream in = assetManager.open(filename)) {
            return in.available();
        } catch (IOException e) {
            Log.e(TAG, "Failed to read asset: " + filename, e);
            return -1;
        }
    }

    private void copyAsset(AssetManager assetManager, String filename, File outFile) {
        try (InputStream in = assetManager.open(filename);
             OutputStream out = new FileOutputStream(outFile)) {
            byte[] buffer = new byte[8192];
            int read;
            while ((read = in.read(buffer)) != -1) {
                out.write(buffer, 0, read);
            }
            out.flush();
        } catch (IOException e) {
            Log.e(TAG, "Failed to copy asset file: " + filename, e);
        }
    }
}
