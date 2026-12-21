/*
** Copyright (c) 2008 - present, Alexis Megas.
** All rights reserved.
**
** Redistribution and use in source and binary forms, with or without
** modification, are permitted provided that the following conditions
** are met:
** 1. Redistributions of source code must retain the above copyright
**    notice, this list of conditions and the following disclaimer.
** 2. Redistributions in binary form must reproduce the above copyright
**    notice, this list of conditions and the following disclaimer in the
**    documentation and/or other materials provided with the distribution.
** 3. The name of the author may not be used to endorse or promote products
**    derived from Dooble without specific prior written permission.
**
** DOOBLE IS PROVIDED BY THE AUTHOR ``AS IS'' AND ANY EXPRESS OR
** IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE IMPLIED WARRANTIES
** OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE ARE DISCLAIMED.
** IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY DIRECT, INDIRECT,
** INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL DAMAGES (INCLUDING, BUT
** NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES; LOSS OF USE,
** DATA, OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND ON ANY
** THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT
** (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE OF
** DOOBLE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.
*/

#ifndef dooble_cryptography_h
#define dooble_cryptography_h

#include <QByteArray>
#include <QObject>
#include <QPair>

class dooble_cryptography: public QObject
{
  Q_OBJECT

 public:
  enum class HashTypes
    {
     KECCAK_512,
     SHA3_512
    };

  static int s_authentication_key_length;
  static int s_encryption_key_length;
  dooble_cryptography(const QByteArray &authentication_key,
		      const QByteArray &encryption_key,
		      const QString &cipher_type,
		      const QString &hash_type,
		      bool &ok);
  dooble_cryptography(const QString &cipher_type,
		      const QString &hash_type);
  ~dooble_cryptography();
  QByteArray encrypt_then_mac(const QByteArray &data) const;
  QByteArray hmac(const QByteArray &message) const;
  QByteArray hmac(const QString &message) const;
  QByteArray mac_then_decrypt(const QByteArray &data) const;
  QPair<QByteArray, QByteArray> keys(void) const;
  bool as_plaintext(void) const;
  bool authenticated(void) const;
  static bool memcmp(const QByteArray &a, const QByteArray &b);
  static void memzero(QByteArray &bytes, const bool clear);
  static void memzero(QString &text, const bool clear);

  template<class T> static void memzero(QVector<T> &vector)
  {
    for(auto &&i : vector)
      i = T();
  }

  void authenticate(const QByteArray &salt,
		    const QByteArray &salted_password,
		    const QString &password);
  void set_authenticated(bool state);
  void set_cipher_type(const QString &cipher_type);
  void set_hash_type(const QString &hash_type);
  void set_keys(const QByteArray &authentication_key,
		const QByteArray &encryption_key,
		bool &ok);

 private:
  QByteArray m_authentication_key;
  QByteArray m_encryption_key;
  QString m_cipher_type;
  bool m_as_plaintext;
  bool m_authenticated;
  dooble_cryptography::HashTypes m_hash_type;
};

#endif
