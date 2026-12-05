package com.athack.trustfall

import android.content.Context
import java.security.MessageDigest

object CryptoVault {
    fun tryDecryptFlag(ctx: Context, tokenHex: String, userId: String, sats: Long, address: String): String? {
        val blob = ctx.assets.open("flag_blob.bin").use { it.readBytes() }
        require(blob.size > 16) { "blob too short" }

        val nonce = blob.copyOfRange(0, 16)
        val enc = blob.copyOfRange(16, blob.size)
        val aad = PolicyEngine.aad(userId, sats, address)
        val key = PolicyEngine.key(tokenHex)

        val plain = enc.copyOf()
        var counter = 0
        var offset = 0
        while (offset < plain.size) {
            val block = MessageDigest.getInstance("SHA-256").digest(
                key + nonce + aad + counter.toByteArray()
            )
            val width = minOf(block.size, plain.size - offset)
            for (i in 0 until width) {
                plain[offset + i] = (plain[offset + i].toInt() xor block[i].toInt()).toByte()
            }
            offset += width
            counter += 1
        }

        val text = plain.toString(Charsets.UTF_8)
        return if (text.startsWith("flag{") && text.endsWith("}")) text else null
    }

    private fun Int.toByteArray(): ByteArray = byteArrayOf(
        ((this ushr 24) and 0xff).toByte(),
        ((this ushr 16) and 0xff).toByte(),
        ((this ushr 8) and 0xff).toByte(),
        (this and 0xff).toByte(),
    )
}
