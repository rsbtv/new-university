package com.athack.trustfall

import android.content.Context
import java.io.File
import java.nio.ByteBuffer
import java.nio.ByteOrder
import java.security.MessageDigest

data class PolicyPack(val secret: String, val deny: Set<String>)
data class PolicyLoadResult(val ok: Boolean, val policy: PolicyPack? = null, val error: String = "")

object PolicyEngine {
    object Target {
        const val address = "bc1qctf0fficialwithdraw0000"
        const val sats = 1337
        const val userId = "guest"
    }

    fun loadFromActivePack(ctx: Context): PolicyLoadResult {
        val externalFilesDir = ctx.getExternalFilesDir(null)
            ?: return PolicyLoadResult(false, error = "no external files dir")
        val file = File(externalFilesDir, "packs/active/policy/policy.bin")
        if (!file.isFile) {
            return PolicyLoadResult(false, error = "policy missing")
        }
        return try {
            PolicyLoadResult(true, parsePolicy(file.readBytes()))
        } catch (t: Throwable) {
            PolicyLoadResult(false, error = "${t::class.java.simpleName}:${t.message ?: ""}")
        }
    }

    fun evaluateWithdrawal(policy: PolicyPack, userId: String, sats: Long, address: String): PolicyDecision {
        if (policy.deny.contains(address)) {
            return PolicyDecision.DENY
        }
        if (sats >= 1_000_000) {
            return PolicyDecision.REVIEW
        }
        return PolicyDecision.ALLOW
    }

    fun policyToken(policy: PolicyPack, userId: String, sats: Long, address: String): String {
        val data = "TRUSTFALL|$userId|$sats|$address|${policy.secret}".toByteArray()
        return sha256(data).joinToString("") { "%02x".format(it) }
    }

    fun aad(userId: String, sats: Long, address: String): ByteArray {
        return "TRUSTFALL|$userId|$sats|$address".toByteArray()
    }

    fun key(tokenHex: String): ByteArray {
        return sha256(tokenHex.toByteArray()).copyOfRange(0, 16)
    }

    private fun sha256(bytes: ByteArray): ByteArray {
        return MessageDigest.getInstance("SHA-256").digest(bytes)
    }

    private fun parsePolicy(bytes: ByteArray): PolicyPack {
        require(bytes.size >= 10) { "short" }
        require(bytes.copyOfRange(0, 4).contentEquals(byteArrayOf(0x4e, 0x56, 0x50, 0x4b))) { "bad magic" }

        val buf = ByteBuffer.wrap(bytes).order(ByteOrder.LITTLE_ENDIAN)
        buf.position(4)
        require((buf.short.toInt() and 0xffff) == 1) { "bad version" }

        val secretLen = buf.short.toInt() and 0xffff
        require(secretLen in 1..256) { "bad secret len" }
        require(buf.remaining() >= secretLen + 2) { "truncated" }

        val secretBytes = ByteArray(secretLen)
        buf.get(secretBytes)
        val secret = String(secretBytes)

        val denyCount = buf.short.toInt() and 0xffff
        val deny = linkedSetOf<String>()
        repeat(denyCount) {
            if (buf.remaining() < 2) return@repeat
            val itemLen = buf.short.toInt() and 0xffff
            if (itemLen !in 1..200 || buf.remaining() < itemLen) return@repeat
            val item = ByteArray(itemLen)
            buf.get(item)
            deny += String(item)
        }

        return PolicyPack(secret, deny)
    }
}
