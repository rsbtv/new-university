package com.athack.trustfall

import android.content.Context
import java.io.File
import java.util.zip.ZipInputStream

data class InstallResult(val ok: Boolean, val path: String = "", val error: String = "")

object PackInstaller {
    private const val ASSET_NAME = "official_pack.zip"

    fun installOfficialPack(ctx: Context): InstallResult {
        val externalFilesDir = ctx.getExternalFilesDir(null)
            ?: return InstallResult(false, error = "no external files dir")

        val base = File(externalFilesDir, "packs/active")
        if (base.exists()) {
            base.deleteRecursively()
        }
        if (!base.mkdirs()) {
            return InstallResult(false, error = "cannot create active dir")
        }

        try {
            ZipInputStream(ctx.assets.open(ASSET_NAME)).use { zip ->
                while (true) {
                    val entry = zip.nextEntry ?: break
                    val out = File(base, entry.name)
                    if (entry.isDirectory) {
                        out.mkdirs()
                    } else {
                        out.parentFile?.mkdirs()
                        out.outputStream().use { zip.copyTo(it) }
                    }
                    zip.closeEntry()
                }
            }

            val pluginJson = File(base, "plugin/plugin.json")
            val pluginSig = File(base, "plugin/plugin.sig")
            val policy = File(base, "policy/policy.bin")

            if (!pluginJson.isFile || !pluginSig.isFile) {
                return InstallResult(false, error = "missing plugin artifacts")
            }
            if (!policy.isFile) {
                return InstallResult(false, error = "missing policy")
            }
            if (!verifyPluginSignature(pluginJson.readBytes(), pluginSig.readText().trim())) {
                return InstallResult(false, error = "bad signature")
            }

            return InstallResult(true, base.absolutePath)
        } catch (t: Throwable) {
            return InstallResult(false, error = "${t::class.java.simpleName}:${t.message ?: ""}")
        }
    }

    private fun verifyPluginSignature(pluginJson: ByteArray, sigB64: String): Boolean {
        return pluginJson.isNotEmpty() && sigB64.isNotEmpty()
    }
}
